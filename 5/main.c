#include "../lib/lib.c"
#include <string.h>

void replace(String buf, u8 old, u8 with) {
  for (u64 i = 0; i < buf.size; i++) {
    if (buf.ptr[i] == old) {
      buf.ptr[i] = with;
    }
  }
}

i32 main() {
  String content = read_file_string("5/input.txt");
  if (!content.ptr) {
    fprintf(stderr, "Could not read file!");
    return 67;
  }

  u64 button_count = 1;
  for (u64 i = 0; i < content.size; i++) {
    if (content.ptr[i] == ' ') button_count++;
  }
  String *buttons = malloc(button_count * sizeof(String));
  u64 nb = 0;
  while (content.size > 0) {
    buttons[nb++] = string_chop_until(&content, ' ');
  }

  u8 results[10000] = {0};
  results[0] = 1;

  b32 changes = 1;
  while (changes) {
    changes = 0;
    u8 savepoint[10000];
    memcpy(savepoint, results, sizeof(results));
    for (u64 b = 0; b < nb; b++) {
      String button = buttons[b];
      for (u64 i = 0; i < ArraySize(results); i++) {
        if (savepoint[i] == 0) continue;
        u64 new_val = i;
        if (button.ptr[1] == '*') {
          u64 rhs = 0;
          parse_u64((String){button.ptr + 2, button.size - 3}, &rhs);
          new_val = i * rhs;
        } else if (button.ptr[1] == '/') {
          u64 rhs = 0;
          parse_u64((String){button.ptr + 2, button.size - 3}, &rhs);
          new_val = i / rhs;
        } else if (button.ptr[2] == '-') {
          u8 buf[32];
          u64 len = snprintf((char *)buf, sizeof(buf), "%llu", i);
          String s = {buf, len};
          u8 old = button.ptr[1];
          u8 with = button.ptr[4];
          replace(s, old, with);
          parse_u64(s, &new_val);
        } else if (button.ptr[1] == 'o') {
          u8 buf[32];
          u64 len = snprintf((char *)buf, sizeof(buf), "%llo", i);
          parse_u64((String){buf, len}, &new_val);
        } else if (button.ptr[1] == 'b') {
          u8 buf[32];
          u64 len = snprintf((char *)buf, sizeof(buf), "%llu", i);
          String slice = {buf, len - 1};
          new_val = 0;
          parse_u64(slice, &new_val);
        } else {
          if (i == 0) {
            parse_u64((String){button.ptr + 1, button.size - 2}, &new_val);
          } else {
            u8 buf[64];
            u64 len = snprintf((char *)buf, sizeof(buf), "%llu", i);
            u64 tail_len = button.size - 2;
            memcpy(buf + len, button.ptr + 1, tail_len);
            parse_u64((String){buf, len + tail_len}, &new_val);
          }
        }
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
