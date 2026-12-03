import os;

fn main() {
    let content: u8[>..] = [];
    guard read_file("3/input.txt", content) else {
        print("Unable to read file!");
        exit(67);
    }

    var map: u8[141][141] = [['.'; 141]; 141];

    var line = 0;
    content.each_split('\n') {
        for c, i in it {
            if c == '#' {
                map[line][i] = '#';
            }
        }
        line += 1;
    }

    var perfect_squares = 0;
    var squares = 0;
    for origin_y in map.len {
        for origin_x in map.len {
            if map[origin_y][origin_x] == '#' {
                for rotation in 0..map.len - min(origin_x, origin_y) {
                    if (origin_x - rotation < 0) {
                        break;
                    }
                    for i in 1..map.len - max(origin_x, origin_y) {
                        if (origin_y + i + rotation >= map.len || origin_x + i - rotation < 0) {
                            break;
                        }
                        let bottom_right = map[origin_y + i + rotation][origin_x + i - rotation];
                        let right = map[origin_y + rotation][origin_x + i];
                        let bottom = map[origin_y + i][origin_x - rotation];
                        if (bottom_right == '#' && right == '#' && bottom == '#') {
                            if (rotation == 0) {
                                perfect_squares += 1;
                            }
                            squares += 1;
                        }
                    }
                }
            }
        }
    }

    print("part 1: ", perfect_squares);
    print("part 2: ", squares);

    return 0;
}
