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
    var results: bool[10000] = [false; 10000];
    results[0] = true;

    for i in 12 {
        var savepoint = results;
        for button in buttons {
            for i in results.len {
                if savepoint[i] == false { continue } // skip no ops

                if button[1] == '*' {
                    let new = i * parse_int(button[2..^1]);
                    if (new >= 10000) { continue };
                    results[new] = true;
                    //print("[*A]: ", new);
                } else if button[1] == '/' {
                    let new = i / parse_int(button[2..^1]);
                    if (new >= 10000) { continue };
                    results[new] = true;
                    //print("[/A]: ", new);
                } else if button[2] == '-' {
                    let s = str(i);
                    let old = button[1];
                    let with = button[4];
                    s.replace(old, with);
                    let new = parse_uint(s);
                    if (new >= 10000) { continue };
                    results[new] = true;
                    //print("[A->B]: ", new);
                } else if button[1] == 'o' {
                    var buf: u8[>..] = [];
                    format_int(buf, i, 8);
                    let new = parse_uint(buf);
                    if (new >= 10000) { continue };
                    results[new] = true;
                    //print("[oct]: ", new);
                } else if button[1] == 'b' {
                    let s = str(i);
                    let slice = s[..^1];
                    let new = parse_uint(slice);
                    if (new >= 10000) { continue };
                    results[new] = true;
                    //print("[bksp]: ", new);
                } else {
                    if i == 0 {
                        let new = parse_uint(button[1..^1]);
                        if (new >= 10000) { continue };
                        results[new] = true;
                        //print("[A]: ", new);
                    } else {
                        var s = str(i);
                        s.append(button[1..^1]);
                        let new = parse_uint(s);
                        if (new >= 10000) { continue };
                        //print("[A]: ", new);
                        results[new] = true;
                    }
                }
            }
        }
    }

    var sum = 0;
    for i in 10000 {
        if (results[i]) {
            sum += i;
        }
    }

    print("part 1: ", sum);
    assert(sum == 40767683);
}
