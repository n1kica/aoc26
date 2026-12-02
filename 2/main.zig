const std = @import("std");

const WAYPOINTS = "roygbvroygbv";

pub fn main(init: std.process.Init) !u8 {
    const content = std.Io.Dir.cwd().readFileAlloc(
        init.io,
        "2/input.txt",
        init.gpa,
        .unlimited,
    ) catch {
        std.debug.print("File could not be read!\n", .{});
        return 67;
    };
    var program: std.ArrayList(u8) = .fromOwnedSlice(content);
    defer program.deinit(init.gpa);

    var current: usize = 0;
    var distance: usize = 0;

    for (program.items) |instruction| {
        const pos = std.mem.indexOfScalar(u8, WAYPOINTS[current..], instruction).?;
        current = (current + pos) % (WAYPOINTS.len / 2);
        distance += pos;
        if (pos == 0) {
            distance += WAYPOINTS.len / 2;
        }
    }

    std.debug.print("part 1: {d}\n", .{distance});

    current = 0;
    distance = 0;

    while (program.items.len > 0) {
        var max = current + WAYPOINTS.len / 2;
        outer: while (max > current) : (max -= 1) {
            const normalized_max = max - current;
            for (program.items, 0..) |instruction, j| {
                if (instruction == WAYPOINTS[max]) {
                    _ = program.swapRemove(j);
                    distance += normalized_max;
                    current = (current + normalized_max) % (WAYPOINTS.len / 2);
                    break :outer;
                }
            }
        }
    }

    std.debug.print("part 2: {d}\n", .{distance});

    return 0;
}
