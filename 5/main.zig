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

    var changes = true;
    while (changes) {
        changes = false;
        const savepoint = results;
        for (buttons) |button| {
            for (0..results.len) |i| {
                if (savepoint[i] == false) continue;
                var new = i;
                if (button[1] == '*') {
                    new = i * try std.fmt.parseInt(usize, button[2 .. button.len - 1], 10);
                } else if (button[1] == '/') {
                    new = i / try std.fmt.parseInt(usize, button[2 .. button.len - 1], 10);
                } else if (button[2] == '-') {
                    const s = try std.fmt.allocPrint(init.gpa, "{d}", .{i});
                    defer init.gpa.free(s);
                    const old = button[1];
                    const with = button[4];
                    replace(s, old, with);
                    new = try std.fmt.parseInt(usize, s, 10);
                } else if (button[1] == 'o') {
                    const buf = try std.fmt.allocPrint(init.gpa, "{o}", .{i});
                    defer init.gpa.free(buf);
                    new = try std.fmt.parseInt(usize, buf, 10);
                } else if (button[1] == 'b') {
                    const s = try std.fmt.allocPrint(init.gpa, "{d}", .{i});
                    defer init.gpa.free(s);
                    const slice = s[0 .. s.len - 1];
                    new = std.fmt.parseInt(usize, slice, 10) catch 0;
                } else {
                    if (i == 0) {
                        new = try std.fmt.parseInt(usize, button[1 .. button.len - 1], 10);
                    } else {
                        var s: std.ArrayList(u8) = .empty;
                        defer s.deinit(init.gpa);
                        try s.print(init.gpa, "{d}", .{i});
                        try s.appendSlice(init.gpa, button[1 .. button.len - 1]);
                        new = try std.fmt.parseInt(usize, s.items, 10);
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
