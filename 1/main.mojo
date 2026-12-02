from std.sys import exit


@fieldwise_init
struct Entry(Copyable, Movable):
    var id: UInt64
    var count: UInt64


def main() raises:
    var content: String
    try:
        content = open("1/input.txt", "r").read()
    except:
        print("File could not be read!")
        exit(67)

    var scores = Dict[UInt64, UInt64]()
    for line in content.splitlines():
        var id = UInt64(atol(line))
        scores[id] = scores.get(id, 0) + 1

    var entries = List[Entry]()
    for item in scores.items():
        entries.append(Entry(item.key, item.value))

    def cmp(a: Entry, b: Entry) -> Bool:
        return a.count > b.count

    sort[stable=True](entries, cmp)

    print("part 1:", entries[0].id * entries[1].id * entries[2].id)
    print(
        "part 2:",
        entries[len(entries) - 1].id
        * entries[len(entries) - 2].id
        * entries[len(entries) - 3].id,
    )
