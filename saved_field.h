#ifndef GDX_SAVED_FIELD_H
#define GDX_SAVED_FIELD_H

/* Objects of this package that write their own JSON fields. A row belongs to a class,
 * so an object takes the rows of its parents too, in the order of the table. */
#define SAVED_SERIAL "com.badlogic.gdx.utils.Json.Serializable"
#define SAVED_LIST "com.badlogic.gdx.utils.Array"

/* An open row says the class of its value; a list row adds to the list it has.
 * A plain row has a number or a boolean, which is never null. */
enum { SAVED_OPEN = 1, SAVED_ADD = 2, SAVED_CLEAR = 4, SAVED_PLAIN = 8 };

typedef struct {
  const char *owner, *key, *field, *type, *part;
  int flags;
} SavedField;

#endif
