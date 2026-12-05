#define LIBDEF static
#define LIB_IMPLEMENTATION
#include "../lib/lib.h"

i32 main() {
  Arena *arena = arena_alloc();
  String content = data_from_file_path(arena, s("4/input.txt"));
  if (!content.size) {
    fprintf(stderr, "Could not read file!");
    return 67;
  }

  String barcode = {push_array_no_zero(arena, u8, content.size), 0};
  u64 pos = 0;
  while (pos < content.size) {
    u64 start = pos;
    while (pos < content.size && content.ptr[pos] != '\n') {
      pos++;
    }
    u64 line_size = pos - start;
    memcpy(barcode.ptr + barcode.size, content.ptr + start, line_size);
    barcode.size += line_size;
    if (pos < content.size) pos++;
  }

  u64 answer = barcode.size;
  for (u64 window_size = 1; window_size < barcode.size; window_size++) {
    u64 window_start = window_size;
    b32 all_match = 1;

    while (window_start < barcode.size) {
      for (u64 offset = 0; offset < window_size; offset++) {
        u64 i = 0;
        while (i * window_size + offset < window_start) {
          if (window_start + offset >= barcode.size) {
            break;
          }
          u64 previous = i * window_size + offset;
          if (barcode.ptr[previous] == barcode.ptr[window_start + offset]) {
            break;
          }
          if (barcode.ptr[previous] != '?' &&
              barcode.ptr[window_start + offset] != '?') {
            all_match = 0;
            break;
          }
          i++;
        }
      }
      window_start += window_size;
    }
    if (all_match) {
      answer = window_size;
      break;
    }
  }

  printf("part 2: %llu\n", answer);

  return 0;
}
