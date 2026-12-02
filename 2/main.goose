import os;

const WAYPOINTS = "roygbvroygbv";

fn main() {
    let program: u8[>..] = [];
    guard read_file("2/input.txt", program) else {
        print("File could not be read!");
        exit(67);
    }

    var current = 0;
    var distance = 0;

    for instruction in program {
        let before, after, found = split_once(WAYPOINTS[current..], instruction);
        current = (current + before.len) % (WAYPOINTS.len / 2);
        distance += before.len;
        if (before.len == 0) {
            distance += WAYPOINTS.len / 2;
        }
    }

    print("part 1: ", distance);

    current = 0;
    distance = 0;

    while program.len > 0 {
        var max = current + WAYPOINTS.len / 2;
        while (max > current) {
            let normalized_max = max - current;
            var stop = false;
            for instruction, j in program {
                if instruction == WAYPOINTS[max] {
                    program.swap_remove(j);
                    distance += normalized_max;
                    stop = true;
                    break;
                }
            }
            if stop {
                current = (current + normalized_max) % (WAYPOINTS.len / 2);
                break;
            }
            max--;
        }
    }

    print("part 2: ", distance);
}
