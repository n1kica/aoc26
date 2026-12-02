import os;
import dictionary;

fn main() {
    let program: u8[>..] = [];
    guard read_file("2/input.txt", program) else {
        print("File could not be read!");
        exit(67);
    }

    const waypoints = "roygbvroygbv";
    var current = 0;
    var distance = 0;

    for instruction in program {
        let before, after, found = split_once(waypoints[current..], instruction);
        current = (current + before.len) % (waypoints.len / 2);
        distance += before.len;
        if (before.len == 0) {
            distance += waypoints.len / 2;
        }
    }

    print("part 1: ", distance);

    current = 0;
    distance = 0;

    while program.len > 0 {
        var max = current + waypoints.len / 2;
        while (max > current) {
            let normalized_max = max - current;
            var stop = false;
            for instruction, j in program {
                if instruction == waypoints[max] {
                    program.swap_remove(j);
                    distance += normalized_max;
                    stop = true;
                    break;
                }
            }
            assert(normalized_max != 0);
            if stop {
                current = (current + normalized_max) % (waypoints.len / 2);
                break;
            }
            max--;
        }
    }

    print("part 2: ", distance);
}
