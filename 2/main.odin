package main

import "core:fmt"
import "core:os"
import "core:strings"

WAYPOINTS := "roygbvroygbv"

main :: proc() {
	content, err := os.read_entire_file("2/input.txt", context.allocator)
	if err != nil {
		fmt.println("File could not be read!")
		os.exit(67)
	}

	current := 0
	distance := 0

	program := strings.builder_make()
	strings.write_bytes(&program, content)
	for instruction in program.buf {
		before := WAYPOINTS[current:][:strings.index_byte(WAYPOINTS[current:], instruction)]
		current = (current + len(before)) % (len(WAYPOINTS) / 2)
		distance += len(before)
		if len(before) == 0 {
			distance += len(WAYPOINTS) / 2
		}
	}

	fmt.println("part 1:", distance)

	current = 0
	distance = 0

	for strings.builder_len(program) > 0 {
		max := current + len(WAYPOINTS) / 2
		for max > current {
			normalized_max := max - current
			stop := false
			outer: for instruction, j in program.buf {
				if instruction == WAYPOINTS[max] {
					unordered_remove(&program.buf, j)
					distance += normalized_max
					stop = true
					break
				}
			}
			if stop {
				current = (current + normalized_max) % (len(WAYPOINTS) / 2)
				break
			}
			max -= 1
		}
	}

	fmt.println("part 2:", distance)
}
