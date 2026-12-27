#ifndef GDX_GL_SLOTS_H
#define GDX_GL_SLOTS_H

/* A Graphics provider may have independent slots. Only enable/disable updates
 * the global aliases, after the provider has processed all its setters. */
static const char *gl_slots[] = {"gl20", "gl30", "gl31", "gl32"};
static const char *gl_readers[] = {"getGL20", "getGL30", "getGL31", "getGL32"};
static const char *gl_writers[] = {"setGL20", "setGL30", "setGL31", "setGL32"};
#endif
