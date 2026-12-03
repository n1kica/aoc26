#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ArraySize(arr) sizeof(arr) / sizeof(arr[0])
#define Min(a, b) (((a) < (b)) ? (a) : (b))
#define Max(a, b) (((a) > (b)) ? (a) : (b))

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef u32 b32;

typedef float f32;
typedef double f64;

typedef struct String {
  u8 *ptr;
  u64 size;
} String;

#define s(s) (String){.ptr = (u8 *)s, .size = sizeof(s) - 1}

String read_file_string(const char *path) {
  FILE *f = fopen(path, "rb");
  String s = {0};
  if (f == NULL) {
    return s;
  }

  fseek(f, 0, SEEK_END);
  u64 size = ftell(f);
  rewind(f);

  u8 *buf = malloc(size + 1);
  if (buf == NULL) {
    fclose(f);
    return (String){0};
  }

  fread(buf, 1, size, f);
  buf[size] = '\0';

  s.size = size;
  s.ptr = buf;

  fclose(f);
  return s;
}

String string_chop_until(String *s, u8 c) {
  String line = {s->ptr, 0};

  while (line.size < s->size && s->ptr[line.size] != c) {
    line.size++;
  }

  u64 advance = line.size;
  if (advance < s->size) advance++;

  s->ptr += advance;
  s->size -= advance;

  return line;
}

i64 string_find_needle(String s, u64 start_pos, u8 needle) {
  u64 i = 0;
  while (start_pos + i < s.size) {
    if (s.ptr[start_pos + i] == needle) return i;
    i++;
  }

  return -1;
}

b32 parse_u64(String s, u64 *out) {
  u64 n = 0;
  b32 success = 1;

  for (u64 i = 0; i < s.size; i++) {
    u8 c = s.ptr[i];
    if (c < '0' || c > '9') {
      success = i != 0;
      break;
    }
    u64 digit = c - '0';

    if (n > (UINT64_MAX - digit) / 10) {
      success = 0;
      break;
    }

    n = n * 10 + digit;
  }

  if (success) *out = n;

  return success;
}
