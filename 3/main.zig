const std = @import("std");

pub fn main(init: std.process.Init) !u8 {
    const content = std.Io.Dir.cwd().readFileAlloc(
        init.io,
        "3/input.txt",
        init.gpa,
        .unlimited,
    ) catch {
        std.debug.print("Unable to read file!\n", .{});
        return 67;
    };
    defer init.gpa.free(content);

    var map_list: std.ArrayList([]const u8) = .empty;
    defer map_list.deinit(init.gpa);

    var lines = std.mem.splitScalar(u8, content, '\n');
    while (lines.next()) |line| {
        try map_list.append(init.gpa, line);
    }
    const map = map_list.items;

    var perfect_squares: usize = 0;
    var squares: usize = 0;

    for (0..map.len) |origin_y| {
        for (0..map.len) |origin_x| {
            if (map[origin_y][origin_x] == '#') {
                for (0..map.len - origin_y) |rotation| {
                    if (origin_x < rotation) break;
                    for (1..map.len - @max(origin_x, origin_y)) |i| {
                        if (origin_y + i + rotation >= map.len or origin_x + i < rotation) break;
                        const bottom_right = map[origin_y + i + rotation][origin_x + i - rotation];
                        const right = map[origin_y + rotation][origin_x + i];
                        const bottom = map[origin_y + i][origin_x - rotation];
                        if (bottom_right == '#' and right == '#' and bottom == '#') {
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

    std.debug.print("part 1: {d}\n", .{perfect_squares});
    std.debug.print("part 2: {d}\n", .{squares});

    return 0;
}
