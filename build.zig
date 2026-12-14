const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const module = b.createModule(.{
        .target = target,
        .optimize = optimize,
        .link_libc = true
    });

    module.addIncludePath(b.path("include"));

    module.addCSourceFiles(.{
        .files = &.{
            "main.c"
        },

        .flags = &.{
            "-std=c11",
            "-Wall",
            "-Werror",
            "-Wextra",
            "-O3",
            "-march=native"
        }
    });

    module.linkSystemLibrary("vte-2.91", .{});

    const exe = b.addExecutable(.{
        .name = "DoomTerm",
        .root_module = module
    });

    b.installArtifact(exe);
}
