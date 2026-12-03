use std::{fs, process};

fn main() {
    let Ok(content) = fs::read("3/input.txt") else {
        println!("Unable to read file!");
        process::exit(67);
    };

    let map: Vec<&[u8]> = content.split(|&b| b == b'\n').collect();
    let mut perfect_squares: usize = 0;
    let mut squares: usize = 0;

    for origin_y in 0..map.len() {
        for origin_x in 0..map.len() {
            if map[origin_y][origin_x] == b'#' {
                for rotation in 0..map.len() - origin_y {
                    if origin_x < rotation {
                        break;
                    }
                    for i in 1..map.len() - origin_x.max(origin_y) {
                        if origin_y + i + rotation >= map.len() || origin_x + i < rotation {
                            break;
                        }
                        let bottom_right = map[origin_y + i + rotation][origin_x + i - rotation];
                        let right = map[origin_y + rotation][origin_x + i];
                        let bottom = map[origin_y + i][origin_x - rotation];
                        if bottom_right == b'#' && right == b'#' && bottom == b'#' {
                            if rotation == 0 {
                                perfect_squares += 1;
                            }
                            squares += 1;
                        }
                    }
                }
            }
        }
    }

    println!("part 1: {}", perfect_squares);
    println!("part 2: {}", squares);
}
