#include "../lib/lib.c"
#include <string.h>

i32 main() {
  String content = read_file_string("4/input.txt");
  if (!content.ptr) {
    fprintf(stderr, "Could not read file!");
    return 67;
  }

  String barcode = {malloc(content.size), 0};
  while (content.size > 0) {
    String line = string_chop_until(&content, '\n');
    memcpy(barcode.ptr + barcode.size, line.ptr, line.size);
    barcode.size += line.size;
  }

  u64 answer = barcode.size;
  for (u64 window_size = 1; window_size < barcode.size; window_size++) {
    u64 window_start = window_size;
    b32 all_match = 1;

    while (window_start < barcode.size) {
      for (u64 offset = 0; offset < window_size; offset++) {
        u64 i = 0;
        while (i * window_size + offset < window_start) {
          u64 previous = i * window_size + offset;
          if (barcode.ptr[previous] == '?') {
            i++;
            continue;
          }
          if (window_start + offset >= barcode.size) {
            break;
          }
          if (barcode.ptr[window_start + offset] == '?') {
            i++;
            continue;
          }
          if (barcode.ptr[previous] != barcode.ptr[window_start + offset]) {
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
