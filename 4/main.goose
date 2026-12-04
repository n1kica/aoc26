import os;

fn ascii(c: u8) -> u8[>..] {
    let out: u8[>..] = [];
    out.push(c);
    out
}

fn main() {
    let content: u8[>..] = [];
    guard read_file("4/input.txt", content) else {
        print("Could not read file!");
        exit(67);
    }

    let splits = split(content[..^1], "\n");

    let barcode: u8[>..] = [];
    join(barcode, splits, "");

    var answer = barcode.len;
    for window_size in 1..barcode.len {
        var window_start = window_size;
        var all_match = true;

        while window_start < barcode.len {
            for offset in window_size {
                var i = 0;
                while i * window_size + offset < window_start {
                    let previous = i * window_size + offset;
                    if barcode[previous] == '?' {
                        i++;
                        continue;
                    }
                    if window_start + offset >= barcode.len {
                        break;
                    }
                    if barcode[window_start + offset] == '?' {
                        i++;
                        continue;
                    }
                    if barcode[previous] != barcode[window_start + offset] {
                        all_match = false;
                        break;
                    }
                    i++;
                }
            }
            window_start += window_size;
        }
        if all_match {
            answer = window_size;
            break;
        }
    }

    print("part 2: ", answer);
}
