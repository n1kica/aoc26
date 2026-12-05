use std::io::Write;
use std::{fs, process};

const LIMIT: usize = 10_000;

fn replace(buf: &mut [u8], old: u8, with: u8) {
    buf.iter_mut()
        .filter(|b| **b == old)
        .for_each(|b| *b = with);
}

fn parse_usize(bytes: &[u8]) -> usize {
    std::str::from_utf8(bytes).unwrap().parse().unwrap()
}

fn press(button: &[u8], i: usize, buf: &mut Vec<u8>) -> usize {
    buf.clear();
    match button[1] {
        b'*' => i * parse_usize(&button[2..button.len() - 1]),
        b'/' => i / parse_usize(&button[2..button.len() - 1]),
        _ if button[2] == b'-' => {
            write!(buf, "{i}").unwrap();
            replace(buf, button[1], button[4]);
            parse_usize(buf)
        }
        b'o' => {
            write!(buf, "{i:o}").unwrap();
            parse_usize(buf)
        }
        b'b' => {
            write!(buf, "{i}").unwrap();
            std::str::from_utf8(&buf[..buf.len() - 1])
                .unwrap()
                .parse()
                .unwrap_or(0)
        }
        _ if i == 0 => parse_usize(&button[1..button.len() - 1]),
        _ => {
            write!(buf, "{i}").unwrap();
            buf.extend_from_slice(&button[1..button.len() - 1]);
            parse_usize(buf)
        }
    }
}

fn main() {
    let Ok(content) = fs::read("5/input.txt") else {
        eprintln!("Could not read file!");
        process::exit(67);
    };

    let buttons: Vec<&[u8]> = content.split(|&b| b == b' ').collect();
    let mut results = [false; LIMIT];
    results[0] = true;

    let mut buf = Vec::new();
    let mut changes = true;
    while changes {
        changes = false;
        let savepoint = results;
        for &button in &buttons {
            for i in savepoint
                .iter()
                .enumerate()
                .filter_map(|(i, &reached)| reached.then_some(i))
            {
                let new = press(button, i, &mut buf);
                if let Some(slot) = results.get_mut(new) {
                    if !*slot {
                        changes = true;
                    }
                    *slot = true;
                }
            }
        }
    }

    let sum: usize = results
        .iter()
        .enumerate()
        .filter_map(|(i, &reached)| reached.then_some(i))
        .sum();

    println!("part 1: {sum}");
}
