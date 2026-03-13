#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct vec {
  size_t len;
  size_t cap;
  int *data;
};

static void vec_init(struct vec *v) {
  v->len = 0;
  v->cap = 0;
  v->data = NULL;
}

static void vec_free(struct vec *v) { free(v->data); }

static void vec_reserve(struct vec *v, size_t new_cap) {
  if (new_cap <= v->cap)
    return;

  int *p = realloc(v->data, new_cap * sizeof(*v->data));
  if (!p) {
    perror("realloc");
    exit(1);
  }

  v->data = p;
  v->cap = new_cap;
}

static void vec_push(struct vec *v, int x) {
  if (v->len == v->cap) {
    size_t new_cap = v->cap ? v->cap * 2 : 8;
    vec_reserve(v, new_cap);
  }

  v->data[v->len++] = x;
}

static int vec_pop(struct vec *v) { return v->data[--v->len]; }

int main(int argc, char *argv[]) {
  struct vec v;
  vec_init(&v);

  for (int i = 0; i < 20; i++)
    vec_push(&v, i);

  for (size_t i = 0; i < v.len; i++)
    printf("%d\n", v.data[i]);

  vec_free(&v);
  return EXIT_SUCCESS;
}
