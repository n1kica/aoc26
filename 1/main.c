#define LIBDEF static
#define LIB_IMPLEMENTATION
#include "../lib/lib.h"

typedef struct {
  int id, count;
} Entry;

int compare(const void *a, const void *b) {
  return ((*(Entry *)b).count - (*(Entry *)a).count);
}

i32 main() {
  Arena *arena = arena_alloc();
  String content = data_from_file_path(arena, s("1/input.txt"));
  if (!content.size) {
    fprintf(stderr, "File could not be read!");
    return 67;
  }

  Entry entries[1000] = {0};

  u64 pos = 0;
  while (pos < content.size) {
    u64 start = pos;
    while (pos < content.size && content.ptr[pos] != '\n') {
      pos++;
    }
    String line = string_from_slice(pos - start, content.ptr + start);
    if (pos < content.size) pos++;
    if (line.size == 0) continue;
    u64 id = u64_from_string(line, 10);
    entries[id].id = id;
    entries[id].count += 1;
  }

  qsort(entries, ArrayCount(entries), sizeof(Entry), compare);

  printf("part 1: %d\n", entries[0].id * entries[1].id * entries[2].id);

  int i = ArrayCount(entries);
  while (entries[--i].count == 0)
    ;

  printf("part 2: %d\n", entries[i].id * entries[i - 1].id * entries[i - 2].id);

  return 0;
}
