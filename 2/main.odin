package main

import "core:fmt"
import "core:os"
import "core:slice"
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

	program := slice.to_dynamic(content)
	for instruction in program {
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

	for len(program) > 0 {
		max := current + len(WAYPOINTS) / 2
		outer: for max > current {
			normalized_max := max - current
			for instruction, j in program {
				if instruction == WAYPOINTS[max] {
					unordered_remove(&program, j)
					distance += normalized_max
					current = (current + normalized_max) % (len(WAYPOINTS) / 2)
					break outer
				}
			}
			max -= 1
		}
	}

	fmt.println("part 2:", distance)
}
