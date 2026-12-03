const std = @import("std");

pub fn split(gpa: std.mem.Allocator, buf: []const u8, sep: u8) ![][]const u8 {
    var out: std.ArrayList([]const u8) = .empty;
    errdefer out.deinit(gpa);
    var it = std.mem.splitScalar(u8, buf, sep);
    while (it.next()) |part| {
        try out.append(gpa, part);
    }
    return out.toOwnedSlice(gpa);
}
