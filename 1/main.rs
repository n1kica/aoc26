use std::{fs, process};

#[derive(Copy, Clone, Default)]
struct Entry {
    id: u64,
    count: u64,
}

fn main() {
    let Ok(content) = fs::read("1/input.txt") else {
        println!("File could not be read!");
        process::exit(67);
    };

    let mut entries = [Entry::default(); 1000];
    for line in content.split(|&b| b == b'\n') {
        let id: u64 = std::str::from_utf8(line).unwrap().parse().unwrap();
        entries[id as usize].id = id;
        entries[id as usize].count += 1;
    }

    entries.sort_by(|a, b| b.count.cmp(&a.count));

    println!("part 1: {}", entries[0].id * entries[1].id * entries[2].id);

    let mut i = entries.len() - 1;
    while entries[i].count == 0 {
        i -= 1;
    }

    println!(
        "part 2: {}",
        entries[i].id * entries[i - 1].id * entries[i - 2].id
    );
}
