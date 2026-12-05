use std::io::Write;
use std::{fs, process};

fn replace(buf: &mut [u8], old: u8, with: u8) {
    for i in 0..buf.len() {
        if buf[i] == old {
            buf[i] = with;
        }
    }
}

fn main() {
    let Ok(content) = fs::read("5/input.txt") else {
        println!("Could not read file!");
        process::exit(67);
    };

    let buttons: Vec<&[u8]> = content.split(|&b| b == b' ').collect();
    let mut results = [false; 10000];
    results[0] = true;

    let mut changes = true;
    while changes {
        changes = false;
        let savepoint = results;
        for &button in &buttons {
            for i in 0..results.len() {
                if savepoint[i] == false {
                    continue;
                }
                let mut new = i;
                if button[1] == b'*' {
                    new = i * std::str::from_utf8(&button[2..button.len() - 1])
                        .unwrap()
                        .parse::<usize>()
                        .unwrap();
                } else if button[1] == b'/' {
                    new = i / std::str::from_utf8(&button[2..button.len() - 1])
                        .unwrap()
                        .parse::<usize>()
                        .unwrap();
                } else if button[2] == b'-' {
                    let mut s: Vec<u8> = Vec::new();
                    write!(s, "{}", i).unwrap();
                    let old = button[1];
                    let with = button[4];
                    replace(&mut s, old, with);
                    new = std::str::from_utf8(&s).unwrap().parse().unwrap();
                } else if button[1] == b'o' {
                    let mut buf: Vec<u8> = Vec::new();
                    write!(buf, "{:o}", i).unwrap();
                    new = std::str::from_utf8(&buf).unwrap().parse().unwrap();
                } else if button[1] == b'b' {
                    let mut s: Vec<u8> = Vec::new();
                    write!(s, "{}", i).unwrap();
                    let slice = &s[..s.len() - 1];
                    new = std::str::from_utf8(slice).unwrap().parse().unwrap_or(0);
                } else {
                    if i == 0 {
                        new = std::str::from_utf8(&button[1..button.len() - 1])
                            .unwrap()
                            .parse()
                            .unwrap();
                    } else {
                        let mut s: Vec<u8> = Vec::new();
                        write!(s, "{}", i).unwrap();
                        s.extend_from_slice(&button[1..button.len() - 1]);
                        new = std::str::from_utf8(&s).unwrap().parse().unwrap();
                    }
                }
                if new < 10000 {
                    if !results[new] {
                        changes = true;
                    }
                    results[new] = true;
                }
            }
        }
    }

    let mut sum: usize = 0;
    for i in 0..10000 {
        if results[i] {
            sum += i;
        }
    }

    println!("part 1: {}", sum);
}
