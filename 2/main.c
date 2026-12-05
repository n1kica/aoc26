#define LIBDEF static
#define LIB_IMPLEMENTATION
#include "../lib/lib.h"

#define WAYPOINTS s("roygbvroygbv")

i32 main() {
  Arena *arena = arena_alloc();
  String program = data_from_file_path(arena, s("2/input.txt"));
  if (!program.size) {
    fprintf(stderr, "File could not be read!");
    return 67;
  }

  u64 current = 0;
  u64 distance = 0;

  for (u64 i = 0; i < program.size; i++) {
    u64 pos = string_find_needle(
                  WAYPOINTS, current, string_from_slice(1, &program.ptr[i]), 0) -
              current;
    current = (current + pos) % (WAYPOINTS.size / 2);
    distance += pos;
    if (pos == 0) {
      distance += WAYPOINTS.size / 2;
    }
  }

  printf("part 1: %llu\n", distance);

  current = 0;
  distance = 0;

  while (program.size > 0) {
    u64 max = current + WAYPOINTS.size / 2;
    b32 stop = 0;
    while (max > current && !stop) {
      u64 normalized_max = max - current;
      for (u64 j = 0; j < program.size; j++) {
        if (program.ptr[j] == WAYPOINTS.ptr[max]) {
          program.ptr[j] = program.ptr[--program.size];
          distance += normalized_max;
          current = (current + normalized_max) % (WAYPOINTS.size / 2);
          stop = 1;
          break;
        }
      }
      max -= 1;
    }
  }

  printf("part 2: %llu\n", distance);

  return 0;
}
