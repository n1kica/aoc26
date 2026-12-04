use std::{fs, process};

fn main() {
    let Ok(content) = fs::read("4/input.txt") else {
        println!("Could not read file!");
        process::exit(67);
    };

    let mut barcode: Vec<u8> = Vec::with_capacity(content.len());
    for line in content.split(|&b| b == b'\n') {
        barcode.extend_from_slice(line);
    }

    let mut answer = barcode.len();
    for window_size in 1..barcode.len() {
        let mut window_start = window_size;
        let mut all_match = true;

        'outer: while window_start < barcode.len() {
            for offset in 0..window_size {
                let mut i = 0;
                while i * window_size + offset < window_start {
                    if window_start + offset >= barcode.len() {
                        break;
                    }
                    let previous = i * window_size + offset;
                    if barcode[previous] == barcode[window_start + offset] {
                        break;
                    }
                    if barcode[previous] != b'?' && barcode[window_start + offset] != b'?' {
                        all_match = false;
                        break 'outer;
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
