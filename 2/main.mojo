from std.sys import exit


def main() raises:
    var program: String
    try:
        program = open("2/input.txt", "r").read()
    except:
        print("File could not be read!")
        exit(67)

    comptime waypoints = "roygbvroygbv"
    var current = 0
    var distance = 0

    for instruction in program.as_bytes():
        var before = waypoints[byte=current:].split(
            StringSpan(unsafe_from_utf8=Span([instruction])), maxsplit=1
        )[0]
        current = (current + before.byte_length()) % (
            waypoints.byte_length() // 2
        )
        distance += before.byte_length()
        if before.byte_length() == 0:
            distance += waypoints.byte_length() // 2

    print("part 1:", distance)

    current = 0
    distance = 0

    while program.byte_length() > 0:
        var max = current + waypoints.byte_length() // 2
        while max > current:
            var normalized_max = max - current
            var stop = False
            for j in range(program.byte_length()):
                if program.as_bytes()[j] == waypoints.as_bytes()[max]:
                    program.unsafe_ptr_mut()[unsafe_offset=j] = program.as_bytes()[
                        program.byte_length() - 1
                    ]
                    program.resize(program.byte_length() - 1)
                    distance += normalized_max
                    stop = True
                    break
            if stop:
                current = (current + normalized_max) % (
                    waypoints.byte_length() // 2
                )
                break
            max -= 1

    print("part 2:", distance)
