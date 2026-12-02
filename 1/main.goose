import os;

struct Entry {
    id:    u64,
    count: u64,
}

fn main() {
    let content: u8[>..] = [];
    guard read_file("1/input.txt", content) else {
        print("File could not be read!");
        exit(67);
    }

    var entries: Entry[1000] = [Entry { .. }; 1000];
    content.each_split("\n") {
        let id = parse_uint(it);
        entries[id].id = id;
        entries[id].count += 1;
    }

    entries.sort() { a, b => a.count > b.count };

    print("part 1: ", entries[0].id * entries[1].id * entries[2].id);

    var i = entries.len - 1;
    while entries[i].count == 0 {
        i -= 1;
    }

    print("part 2: ", entries[i].id * entries[i - 1].id * entries[i - 2].id);

    return 0;
}
