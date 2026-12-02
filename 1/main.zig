const std = @import("std");

const Entry = struct {
    id: usize = 0,
    count: usize = 0,

    fn descByCount(_: void, a: Entry, b: Entry) bool {
        return a.count > b.count;
    }
};

pub fn main(init: std.process.Init) !u8 {
    const content = std.Io.Dir.cwd().readFileAlloc(
        init.io,
        "1/input.txt",
        init.gpa,
        .unlimited,
    ) catch {
        std.debug.print("File could not be read!\n", .{});
        return 67;
    };
    defer init.gpa.free(content);

    var entries: [1000]Entry = @splat(.{});

    var lines = std.mem.splitScalar(u8, content, '\n');
    while (lines.next()) |line| {
        const id = try std.fmt.parseInt(usize, line, 10);
        entries[id].id = id;
        entries[id].count += 1;
    }

    std.mem.sort(Entry, &entries, {}, Entry.descByCount);

    std.debug.print("part 1: {d}\n", .{entries[0].id * entries[1].id * entries[2].id});

    var i: usize = entries.len - 1;
    while (entries[i].count == 0) : (i -= 1) {}

    std.debug.print("part 2: {d}\n", .{entries[i].id * entries[i - 1].id * entries[i - 2].id});

    return 0;
}
