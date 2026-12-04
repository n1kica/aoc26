import os;

fn main() {
    let content: u8[>..] = [];
    guard read_file("4/input.txt", content) else {
        print("Could not read file!");
        exit(67);
    }

    let barcodes = split(content[..^1], "\n");

    //let barcode = "rrbr";

    let repeat = get_logest_repeat("brr");
    assert(repeat == 3);
    let repeat = get_logest_repeat("rbb");
    assert(repeat == 3);
    let repeat = get_logest_repeat("rbr");
    assert(repeat == 2);
    let repeat = get_logest_repeat("asdeas");
    assert(repeat == 4);

    print("asdeas");
    print(repeat);
}

struct Instruction {
    c:      u8,
    evaled: bool,
}

fn get_logest_repeat(barcode: u8[:]) -> i64 {
    let instruction: Instruction[>..] = [];
    instruction.push(Instruction { barcode[0], barcode[0] != '?' });
    var current = 0;
    var repeat = 1;

    for digit, i in barcode[1..] {
        instruction.push(Instruction { digit, digit != '?' });
        if digit == instruction[current].c {
            //print("iter = ", i + 1);
            current++;
            current = current % repeat;
        } else {
            current = 0;
            repeat = instruction.len;
        }
    }
    return repeat;
}
