const std = @import("std");

pub fn main(init: std.process.Init) !u8 {
    const content = std.Io.Dir.cwd().readFileAlloc(
        init.io,
        "4/input.txt",
        init.gpa,
        .unlimited,
    ) catch {
        std.debug.print("Could not read file!\n", .{});
        return 67;
    };
    defer init.gpa.free(content);

    var barcode: std.ArrayList(u8) = .empty;
    defer barcode.deinit(init.gpa);

    var lines = std.mem.splitScalar(u8, content, '\n');
    while (lines.next()) |line| {
        try barcode.appendSlice(init.gpa, line);
    }

    var answer: usize = barcode.items.len;
    for (1..barcode.items.len) |window_size| {
        var window_start: usize = window_size;
        var all_match = true;

        while (window_start < barcode.items.len) {
            for (0..window_size) |offset| {
                var i: usize = 0;
                while (i * window_size + offset < window_start) : (i += 1) {
                    const previous = i * window_size + offset;
                    if (barcode.items[previous] == '?') {
                        continue;
                    }
                    if (window_start + offset >= barcode.items.len) {
                        break;
                    }
                    if (barcode.items[window_start + offset] == '?') {
                        continue;
                    }
                    if (barcode.items[previous] != barcode.items[window_start + offset]) {
                        all_match = false;
                        break;
                    }
                }
            }
            window_start += window_size;
        }
        if (all_match) {
            answer = window_size;
            break;
        }
    }

    std.debug.print("part 2: {d}\n", .{answer});

    return 0;
}
