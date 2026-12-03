#include "../lib/lib.c"

typedef struct {
  int id, count;
} Entry;

int compare(const void *a, const void *b) {
  return ((*(Entry *)b).count - (*(Entry *)a).count);
}

i32 main() {
  String content = read_file_string("1/input.txt");
  if (!content.ptr) {
    fprintf(stderr, "File could not be read!");
    return 67;
  }

  String line;
  Entry entries[1000] = {0};

  while ((line = string_chop_until(&content, '\n')).size > 0) {
    u64 id = 0;
    parse_u64(line, &id);
    entries[id].id = id;
    entries[id].count += 1;
  }

  qsort(entries, ArraySize(entries), sizeof(Entry), compare);

  printf("part 1: %d\n", entries[0].id * entries[1].id * entries[2].id);

  int i = ArraySize(entries);
  while (entries[--i].count == 0)
    ;

  printf("part 2: %d\n", entries[i].id * entries[i - 1].id * entries[i - 2].id);

  return 0;
}
