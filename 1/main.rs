use std::collections::HashMap;

struct Entry {
    id: u64,
    count: u64,
}

fn main() {
    let Ok(content) = std::fs::read_to_string("1/input.txt") else {
        println!("File could not be read!");
        std::process::exit(67);
    };

    let mut scores: HashMap<u64, u64> = HashMap::new();
    for line in content.split_terminator('\n') {
        let id = line.parse::<u64>().unwrap();
        *scores.entry(id).or_insert(0) += 1;
    }

    let mut entries: Vec<Entry> = Vec::new();
    for (id, count) in scores {
        entries.push(Entry { id, count });
    }
    entries.sort_by(|a, b| b.count.cmp(&a.count));

    println!("part 1: {}", entries[0].id * entries[1].id * entries[2].id);
    println!(
        "part 2: {}",
        entries[entries.len() - 1].id
            * entries[entries.len() - 2].id
            * entries[entries.len() - 3].id
    );
}
