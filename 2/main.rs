use std::{fs, process};

const WAYPOINTS: &str = "roygbvroygbv";

fn main() {
    let Ok(mut program) = fs::read("2/input.txt") else {
        println!("File could not be read!");
        process::exit(67);
    };

    let mut current: usize = 0;
    let mut distance: usize = 0;

    for &instruction in &program {
        let pos = WAYPOINTS.as_bytes()[current..]
            .iter()
            .position(|&b| b == instruction)
            .unwrap();
        current = (current + pos) % (WAYPOINTS.len() / 2);
        distance += pos;
        if pos == 0 {
            distance += WAYPOINTS.len() / 2;
        }
    }

    println!("part 1: {}", distance);

    current = 0;
    distance = 0;

    while program.len() > 0 {
        let mut max = current + WAYPOINTS.len() / 2;
        let mut stop = false;
        while max > current && !stop {
            let normalized_max = max - current;
            for j in 0..program.len() {
                let instruction = program[j];
                if instruction == WAYPOINTS.as_bytes()[max] {
                    program.swap_remove(j);
                    distance += normalized_max;
                    current = (current + normalized_max) % (WAYPOINTS.len() / 2);
                    stop = true;
                    break;
                }
            }
            max -= 1;
        }
    }

    println!("part 2: {}", distance);
}
