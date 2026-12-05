#define LIB_IMPLEMENTATION
#include "../lib/lib.h"

internal void replace(String buf, u8 old, u8 with) {
  for (u64 i = 0; i < buf.size; i++) {
    if (buf.ptr[i] == old) {
      buf.ptr[i] = with;
    }
  }
}

i32 main() {
  Arena *arena = arena_alloc();
  String content = data_from_file_path(arena, s("5/input.txt"));
  if (!content.size) {
    fprintf(stderr, "Could not read file!");
    return 67;
  }

  u8 space = ' ';
  StringList button_list = string_split(arena, content, &space, 1, 0);

  u8 results[10000] = {0};
  results[0] = 1;

  b32 changes = 1;
  while (changes) {
    changes = 0;
    u8 savepoint[10000];
    MemoryCopyArray(savepoint, results);
    for (StringNode *node = button_list.first; node != 0; node = node->next) {
      String button = node->string;
      for (u64 i = 0; i < ArrayCount(results); i++) {
        if (savepoint[i] == 0) continue;
        Temp scratch = scratch_begin(&arena, 1);
        u64 new_val = i;
        if (button.ptr[1] == '*') {
          new_val =
              i * u64_from_string(
                      string_from_slice(button.size - 3, button.ptr + 2), 10);
        } else if (button.ptr[1] == '/') {
          new_val =
              i / u64_from_string(
                      string_from_slice(button.size - 3, button.ptr + 2), 10);
        } else if (button.ptr[2] == '-') {
          String s = string_from_u64(scratch.arena, i, 10, 0, 0);
          replace(s, button.ptr[1], button.ptr[4]);
          new_val = u64_from_string(s, 10);
        } else if (button.ptr[1] == 'o') {
          String buf =
              string_skip(string_from_u64(scratch.arena, i, 8, 0, 0), 2);
          new_val = u64_from_string(buf, 10);
        } else if (button.ptr[1] == 'b') {
          String s = string_from_u64(scratch.arena, i, 10, 0, 0);
          String slice = string_chop(s, 1);
          new_val = u64_from_string(slice, 10);
        } else {
          if (i == 0) {
            new_val = u64_from_string(
                string_from_slice(button.size - 2, button.ptr + 1), 10);
          } else {
            String s = string_cat(
                scratch.arena, string_from_u64(scratch.arena, i, 10, 0, 0),
                string_from_slice(button.size - 2, button.ptr + 1));
            new_val = u64_from_string(s, 10);
          }
        }
        scratch_end(scratch);
        if (new_val < 10000) {
          if (!results[new_val]) {
            changes = 1;
          }
          results[new_val] = 1;
        }
      }
    }
  }

  u64 sum = 0;
  for (u64 i = 0; i < 10000; i++) {
    if (results[i]) {
      sum += i;
    }
  }

  printf("part 1: %llu\n", sum);

  return 0;
}
