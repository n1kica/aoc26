package main

import "core:fmt"
import "core:os"
import "core:slice"
import "core:strconv"
import "core:strings"

Entry :: struct {
	id:    u64,
	count: u64,
}

main :: proc() {
	content, err := os.read_entire_file("1/input.txt", context.allocator)
	if err != nil {
		fmt.println("File could not be read!")
		os.exit(67)
	}

	scores := make(map[u64]u64)
	text := string(content)
	for line in strings.split_iterator(&text, "\n") {
		id, _ := strconv.parse_u64(line, 10)
		scores[id] += 1
	}

	entries := make([dynamic]Entry)
	for id, count in scores {
		append(&entries, Entry{id, count})
	}
	slice.stable_sort_by(entries[:], proc(a, b: Entry) -> bool {return a.count > b.count})

	fmt.println("part 1:", entries[0].id * entries[1].id * entries[2].id)
	fmt.println(
		"part 2:",
		entries[len(entries) - 1].id * entries[len(entries) - 2].id * entries[len(entries) - 3].id,
	)
}
