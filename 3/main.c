#define LIBDEF static
#define LIB_IMPLEMENTATION
#include "../lib/lib.h"

i32 main() {
  Arena *arena = arena_alloc();
  String content = data_from_file_path(arena, s("3/input.txt"));
  if (!content.size) {
    fprintf(stderr, "Unable to read file!");
    return 67;
  }

  i64 map_len = string_find_needle(content, 0, s("\n"), 0);
  u8(*map)[map_len + 1] = (void *)content.ptr;

  i64 perfect_squares = 0;
  i64 squares = 0;

  for (i64 origin_y = 0; origin_y < map_len; origin_y++) {
    for (i64 origin_x = 0; origin_x < map_len; origin_x++) {
      if (map[origin_y][origin_x] == '#') {
        for (i64 rotation = 0; rotation < map_len - origin_y; rotation++) {
          if (origin_x - rotation < 0) {
            break;
          }
          for (i64 i = 1; i < map_len - Max(origin_x, origin_y); i++) {
            if (origin_y + i + rotation >= map_len ||
                origin_x + i - rotation < 0) {
              break;
            }
            u8 bottom_right =
                map[origin_y + i + rotation][origin_x + i - rotation];
            u8 right = map[origin_y + rotation][origin_x + i];
            u8 bottom = map[origin_y + i][origin_x - rotation];
            if (bottom_right == '#' && right == '#' && bottom == '#') {
              if (rotation == 0) {
                perfect_squares += 1;
              }
              squares += 1;
            }
          }
        }
      }
    }
  }

  printf("part 1: %lld\n", perfect_squares);
  printf("part 2: %lld\n", squares);

  return 0;
}
