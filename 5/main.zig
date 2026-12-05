const std = @import("std");
const lib = @import("lib");

fn replace(buf: []u8, old: u8, with: u8) void {
    for (0..buf.len) |i| {
        if (buf[i] == old) {
            buf[i] = with;
        }
    }
}

pub fn main(init: std.process.Init) !u8 {
    const content = std.Io.Dir.cwd().readFileAlloc(
        init.io,
        "5/input.txt",
        init.gpa,
        .unlimited,
    ) catch {
        std.debug.print("Could not read file!\n", .{});
        return 67;
    };
    defer init.gpa.free(content);

    const buttons = try lib.split(init.gpa, content, ' ');
    defer init.gpa.free(buttons);

    var results: [10000]bool = @splat(false);
    results[0] = true;

    var buf: std.ArrayList(u8) = .empty;
    defer buf.deinit(init.gpa);

    var changes = true;
    while (changes) {
        changes = false;
        const savepoint = results;
        for (buttons) |button| {
            for (0..results.len) |i| {
                if (savepoint[i] == false) continue;
                var new = i;
                buf.clearRetainingCapacity();
                if (button[1] == '*') {
                    new = i * try std.fmt.parseInt(usize, button[2 .. button.len - 1], 10);
                } else if (button[1] == '/') {
                    new = i / try std.fmt.parseInt(usize, button[2 .. button.len - 1], 10);
                } else if (button[2] == '-') {
                    try buf.print(init.gpa, "{d}", .{i});
                    const old = button[1];
                    const with = button[4];
                    replace(buf.items, old, with);
                    new = try std.fmt.parseInt(usize, buf.items, 10);
                } else if (button[1] == 'o') {
                    try buf.print(init.gpa, "{o}", .{i});
                    new = try std.fmt.parseInt(usize, buf.items, 10);
                } else if (button[1] == 'b') {
                    try buf.print(init.gpa, "{d}", .{i});
                    const slice = buf.items[0 .. buf.items.len - 1];
                    new = std.fmt.parseInt(usize, slice, 10) catch 0;
                } else {
                    if (i == 0) {
                        new = try std.fmt.parseInt(usize, button[1 .. button.len - 1], 10);
                    } else {
                        try buf.print(init.gpa, "{d}", .{i});
                        try buf.appendSlice(init.gpa, button[1 .. button.len - 1]);
                        new = try std.fmt.parseInt(usize, buf.items, 10);
                    }
                }
                if (new < 10000) {
                    if (!results[new]) {
                        changes = true;
                    }
                    results[new] = true;
                }
            }
        }
    }

    var sum: usize = 0;
    for (0..10000) |i| {
        if (results[i]) {
            sum += i;
        }
    }

    std.debug.print("part 1: {d}\n", .{sum});

    return 0;
}
