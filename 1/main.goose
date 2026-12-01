import os;
import dictionary;

struct Entry {
    id: u64, count: u64,
}

fn main() {
    let content: u8[>..] = [];

    guard read_file("1/input.txt", content) else {
        print("File could not be read!");
        exit(67);
    }

    let scores = dictionary<u64, u64> {};
    content[..^1].each_split("\n") {
        let id = parse_uint(it);
        scores.update(id, 0) { it += 1; };
    }

    let entries: Entry[>..] = [];
    scores.each() {
        id, count => {
            entries.push(Entry { id, count });
        }
    }

    entries.sort() { a, b => a.count > b.count };

    print("part 1: ", entries[0].id * entries[1].id * entries[2].id);
    print("part 2: ", entries[entries.len - 1].id * entries[entries.len - 2].id * entries[entries.len - 3].id);
}
