const WAYPOINTS: &str = "roygbvroygbv";

fn main() {
    let Ok(mut program) = std::fs::read_to_string("2/input.txt") else {
        println!("File could not be read!");
        std::process::exit(67);
    };

    let mut current: usize = 0;
    let mut distance: usize = 0;

    for instruction in program.chars() {
        let (before, _) = WAYPOINTS[current..].split_once(instruction).unwrap();
        current = (current + before.len()) % (WAYPOINTS.len() / 2);
        distance += before.len();
        if before.len() == 0 {
            distance += WAYPOINTS.len() / 2;
        }
    }

    println!("part 1: {}", distance);

    current = 0;
    distance = 0;

    while program.len() > 0 {
        let mut max = current + WAYPOINTS.len() / 2;
        while max > current {
            let normalized_max = max - current;
            let mut stop = false;
            for j in 0..program.len() {
                if program.as_bytes()[j] == WAYPOINTS.as_bytes()[max] {
                    program.remove(j);
                    distance += normalized_max;
                    stop = true;
                    break;
                }
            }
            if stop {
                current = (current + normalized_max) % (WAYPOINTS.len() / 2);
                break;
            }
            max -= 1;
        }
    }

    println!("part 2: {}", distance);
}
