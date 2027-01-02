#ifndef GDX_GAME_TIMER_H
#define GDX_GAME_TIMER_H
#define TIMER_NAME "com.badlogic.gdx.utils.Timer"

/* libGDX wakes a thread for due tasks and posts them to the application. The
 * host frame checks the same queues here, so tasks still run between frames. */
static zx_value timers;

static double timer_now(void) {
  return floor(zxv_now());
}

static void timer_delay(zx_value timer, double delay) {
  zx_value tasks = u_get(timer, "_tasks");
  for (int i = 0; i < zxv_length(tasks); i++) {
    zx_value task = u_at(tasks, i);
    u_number(task, "_execute", u_num(task, "_execute") + delay);
  }
}

static zx_value timer_life(zx_value binding, zx_value args) {
  zx_value group = u_at(binding, 0), instances = u_get(group, "instances");
  int op = u_int(binding, 1);
  if (op == LIFE_PAUSE) {
    u_number(group, "paused", timer_now());
  } else if (op == LIFE_RESUME) {
    double delay = timer_now() - u_num(group, "paused");
    for (int i = 0; i < zxv_length(instances); i++) {
      timer_delay(u_at(instances, i), delay);
    }
    u_number(group, "paused", 0);
  } else {
    u_set(group, "posted", zxv_array());
    u_set(group, "instances", zxv_array());
    if (zxv_equal(timers, group)) {
      timers = zxv_null();
    }
    zxv_method1(u_get(group, "app"), "removeLifecycleListener", group);
  }
  return zxv_undefined();
}

static zx_value timer_group(void) {
  zx_value app = u_get(services, "app");
  if (zxv_truth(timers)) {
    if (zxv_equal(u_get(timers, "app"), app)) {
      return timers;
    }
    zxv_method0(timers, "dispose");
  }
  if (u_is_null(app)) {
    game_error("NullPointerException", "Gdx.app");
  }
  zx_value group =
      zxv_record("app", app, "instances", zxv_array(), "posted", zxv_array(),
                 "instance", zxv_null(), "paused", zxv_number(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"pause", "resume", "dispose"};
    for (int i = 0; i <= LIFE_DISPOSE; i++) {
      gdx_share(methods, names[i], timer_life, i, 0);
    }
  }
  zxv_set_prototype(group, methods);

  zxv_method1(app, "addLifecycleListener", group);
  timers = group;
  return group;
}

static zx_value timer_run_posted(zx_value group, zx_value args) {
  zx_value posted = u_get(group, "posted");
  u_set(group, "posted", zxv_array());
  for (int i = 0; i < zxv_length(posted); i++) {
    run_task(u_at(posted, i));
  }
  return zxv_undefined();
}

static void timer_post(zx_value group, zx_value task) {
  zx_value posted = u_get(group, "posted");
  if (!zxv_length(posted)) {
    zxv_method1(u_get(task, "_app"), "postRunnable",
                zxv_record("run", zxv_bind(timer_run_posted, group)));
  }
  u_push(posted, task);
}

static void timer_unpost(zx_value group, zx_value task) {
  while (list_drop(u_get(group, "posted"), task)) {
  }
}

static void timer_tick(zx_value app) {
  zx_value group = timers;
  if (!zxv_truth(group) || !zxv_equal(u_get(group, "app"), app) ||
      u_num(group, "paused")) {
    return;
  }
  double now = timer_now();
  zx_value instances = u_get(group, "instances");
  for (int i = 0; i < zxv_length(instances); i++) {
    zx_value tasks = u_get(u_at(instances, i), "_tasks");
    for (int j = 0; j < zxv_length(tasks); j++) {
      zx_value task = u_at(tasks, j);
      int repeat = u_num(task, "_repeat");
      if (u_num(task, "_execute") > now) {
        continue;
      }
      if (!repeat) {
        u_set(task, "_timer", zxv_null());
        list_drop(tasks, task);
        j--;
      } else {
        u_number(task, "_execute", now + u_num(task, "_interval"));
        u_number(task, "_repeat", repeat > 0 ? repeat - 1 : repeat);
      }
      timer_post(group, task);
    }
  }
}

static void task_reset(zx_value task) {
  u_number(task, "_execute", 0);
  u_set(task, "_timer", zxv_null());
}

static zx_value task_cancel(zx_value task, zx_value args) {
  timer_unpost(timer_group(), task);
  zx_value timer = u_get(task, "_timer");
  if (!u_is_null(timer)) {
    list_drop(u_get(timer, "_tasks"), task);
  }
  task_reset(task);
  return zxv_undefined();
}

static zx_value task_scheduled(zx_value task, zx_value args) {
  return zxv_boolean(!u_is_null(u_get(task, "_timer")));
}

static zx_value task_new(zx_value unused, zx_value args) {
  zx_value self = zxv_object(), app = u_get(services, "app");
  if (u_is_null(app)) {
    game_error("IllegalStateException", "Gdx.app not available.");
  }
  u_set(self, "_app", app);
  u_number(self, "_interval", 0);
  u_number(self, "_repeat", 0);
  task_reset(self);
  zx_value methods;
  if (gdx_class(self, "task", 0, &methods)) {
    gdx_share_self(methods, "cancel", task_cancel);
    gdx_share_self(methods, "isScheduled", task_scheduled);
    gdx_identify(methods, TIMER_NAME ".Task");
  }

  u_set(self, "getExecuteTimeMillis", getter(self, "_execute"));
  return self;
}

enum { TM_SCHEDULE, TM_POST, TM_STOP, TM_START, TM_CLEAR, TM_EMPTY, TM_DELAY };

static zx_value timer_schedule(zx_value self, zx_value args, int posting) {
  zx_value task = u_at(args, 0), group = timer_group();
  if (u_is_null(task)) {
    game_error("NullPointerException", "task");
  }
  if (!u_is_null(u_get(task, "_timer"))) {
    game_error("IllegalArgumentException", "The same task may not be scheduled twice.");
  }
  int n = posting ? 1 : zxv_length(args);
  double now = timer_now(), paused = u_num(group, "paused"),
         execute = now + (n > 1 ? trunc((float)u_at_number(args, 1) * 1000.0f) : 0);
  u_set(task, "_timer", self);
  u_number(task, "_execute", paused > 0 ? execute - (now - paused) : execute);
  u_number(task, "_interval", n > 2 ? trunc((float)u_at_number(args, 2) * 1000.0f) : 0);
  u_number(task, "_repeat", n > 3 ? u_int(args, 3) : n > 2 ? -1 : 0);
  u_push(u_get(self, "_tasks"), task);
  return task;
}

static zx_value timer_method(zx_value binding, zx_value args) {
  zx_value self = u_at(binding, 0);
  int op = u_int(binding, 1);
  if (op == TM_SCHEDULE || op == TM_POST) {
    return timer_schedule(self, args, op == TM_POST);
  }
  if (op == TM_EMPTY) {
    return zxv_boolean(!zxv_length(u_get(self, "_tasks")));
  }
  if (op == TM_DELAY) {
    timer_delay(self, u_at_number(args, 0));
    return zxv_undefined();
  }
  zx_value group = timer_group(), instances = u_get(group, "instances");
  if (op == TM_STOP) {
    if (list_drop(instances, self)) {
      u_number(self, "_stopped", timer_now());
    }
  } else if (op == TM_CLEAR) {
    zx_value tasks = u_get(self, "_tasks");
    for (int i = 0; i < zxv_length(tasks); i++) {
      timer_unpost(group, u_at(tasks, i));
      task_reset(u_at(tasks, i));
    }
    u_set(self, "_tasks", zxv_array());
  } else {
    for (int i = 0; i < zxv_length(instances); i++) {
      if (zxv_equal(u_at(instances, i), self)) {
        return zxv_undefined();
      }
    }
    u_push(instances, self);
    if (u_num(self, "_stopped") > 0) {
      timer_delay(self, timer_now() - u_num(self, "_stopped"));
      u_number(self, "_stopped", 0);
    }
  }
  return zxv_undefined();
}

static zx_value timer_new(zx_value unused, zx_value args) {
  zx_value self = zxv_record("_tasks", zxv_array(), "_stopped", zxv_number(0));

  static zx_value methods;
  if (gdx_new_methods(&methods)) {
    static const char *const names[] = {"scheduleTask", "postTask", "stop", "start",
                                        "clear",        "isEmpty",  "delay"};
    for (int i = 0; i <= TM_DELAY; i++) {
      gdx_share(methods, names[i], timer_method, i, 0);
    }
    gdx_identify(methods, TIMER_NAME);
  }
  zxv_set_prototype(self, methods);

  zxv_method0(self, "start");
  return self;
}

static zx_value timer_shared(zx_value unused, zx_value args) {
  zx_value group = timer_group();
  if (u_is_null(u_get(group, "instance"))) {
    u_set(group, "instance", timer_new(zxv_null(), zxv_array()));
  }
  return u_get(group, "instance");
}

static zx_value timer_static(zx_value post, zx_value args) {
  return timer_schedule(timer_shared(zxv_null(), args), args, zxv_truth(post));
}

static zx_value task_class(void) {
  return gdx_register(zxv_bind(task_new, zxv_null()), TIMER_NAME ".Task",
                      GDX_STATIC | GDX_MEMBER | GDX_DEFAULT_CTOR, NULL);
}

static zx_value timer_class(zx_value task) {
  timers = zxv_null();
  zx_value timer = zxv_bind(timer_new, zxv_null());
  u_set(timer, "instance", zxv_bind(timer_shared, zxv_null()));
  u_set(timer, "post", zxv_bind(timer_static, zxv_boolean(1)));
  u_set(timer, "schedule", zxv_bind(timer_static, zxv_boolean(0)));
  u_set(timer, "Task", task);
  return gdx_register(timer, TIMER_NAME, GDX_DEFAULT_CTOR, NULL);
}
#endif
