import os;

fn ascii(c: u8) -> u8[>..] {
    let out: u8[>..] = [];
    out.push(c);
    out
}

fn replace(buf: u8[>..]&, old: u8, with: u8) {
    for i in buf.len {
        if buf[i] == old {
            buf[i] = with;
        }
    }
}

fn main() {
    let content: u8[>..] = [];
    guard read_file("5/input.txt", content) else {
        print("Could not read file!");
        exit(67);
    }

    let buttons = content[..^1].split(" ");
    //let button = buttons[0];
    //var result:  u64        = 1;
    var results: bool[1000] = [false; 1000];
    results[0] = true;

    //let i = 81;
    //var local_results: bool[1000] = [false; 1000];
    //local_results[0] = true;

    for i in 3 {
        var savepoint = results;
        var local_results = savepoint;
        for button in buttons {
            local_results.copy_from(savepoint);
            for i in results.len {
                if savepoint[i] == false { continue } // skip no ops

                if button[1] == '*' {
                    let new = i * parse_int(button[2..^1]);
                    local_results[new] = true;
                    print("[*A]: ", new);
                } else if button[1] == '/' {
                    let new = i / parse_int(button[2..^1]);
                    local_results[new] = true;
                    print("[/A]: ", new);
                } else if button[2] == '-' {
                    let s = str(i);
                    let old = button[1];
                    let with = button[4];
                    s.replace(old, with);
                    let new = parse_uint(s);
                    local_results[new] = true;
                    print("[A->B]: ", new);
                } else if button[1] == 'o' {
                    var buf: u8[>..] = [];
                    format_int(buf, i, 8);
                    let new = parse_uint(buf);
                    local_results[new] = true;
                    print("[oct]: ", new);
                } else if button[1] == 'b' {
                    let s = str(i);
                    let slice = s[..^1];
                    let new = parse_uint(slice);
                    local_results[new] = true;
                    print("[bksp]: ", new);
                } else {
                    if i == 0 {
                        let new = parse_uint(button[1..^1]);
                        local_results[new] = true;
                        print("[A]: ", new);
                    } else {
                        var s = str(i);
                        s.append(button[1..^1]);
                        let new = parse_uint(s);
                        print("[A]: ", new);
                        local_results[new] = true;
                    }
                }

                for val, i in local_results {
                    if val {
                        results[i] = true;
                    }
                }
            }
        }
    }

    var sum = 0;
    for i in 1000 {
        if (results[i]) {
            sum += i;
        }
    }
    print("part 1: ", sum);
}
