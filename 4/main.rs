use std::{fs, process};

fn main() {
    let Ok(content) = fs::read("4/input.txt") else {
        println!("Could not read file!");
        process::exit(67);
    };

    let mut barcode: Vec<u8> = Vec::new();
    for line in content.split(|&b| b == b'\n') {
        barcode.extend_from_slice(line);
    }

    let mut answer = barcode.len();
    for window_size in 1..barcode.len() {
        let mut window_start = window_size;
        let mut all_match = true;

        while window_start < barcode.len() {
            for offset in 0..window_size {
                let mut i = 0;
                while i * window_size + offset < window_start {
                    let previous = i * window_size + offset;
                    if barcode[previous] == b'?' {
                        i += 1;
                        continue;
                    }
                    if window_start + offset >= barcode.len() {
                        break;
                    }
                    if barcode[window_start + offset] == b'?' {
                        i += 1;
                        continue;
                    }
                    if barcode[previous] != barcode[window_start + offset] {
                        all_match = false;
                        break;
                    }
                    i += 1;
                }
            }
            window_start += window_size;
        }
        if all_match {
            answer = window_size;
            break;
        }
    }

    println!("part 2: {}", answer);
}
