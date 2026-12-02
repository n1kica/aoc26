import os;
import dictionary;

fn main() {
    let content: u8[>..] = [];
    guard read_file("2/input.txt", content) else {
        print("File could not be read!");
        exit(67);
    }
    let content = "rybryb ";

    const waypoints = "roygbvroygbv";
    var i = 0;
    var distance = 0;

    for waypoint in content[..^1] {
        let temp: u8[>..] = [];
        temp.push(waypoint);
        print("waypoint = ", temp);
        let before, after, found = split_once(waypoints[i..], waypoint);
        print("before = ", before, ", taken = ", before.len, ", travel = ", before.len);
        i = (i + before.len) % (waypoints.len / 2);
        print(i);
        distance += before.len;
        if (before.len == 0) {
            distance += waypoints.len / 2;
        }
    }

    print(distance)
}
