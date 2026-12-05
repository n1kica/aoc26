fn ascii(c: u8) -> u8[>..] {
    let out: u8[>..] = [];
    out.push(c);
    out
}

fn replace(buf: u8[>..]&, old: u8, with: u8) {
    for i in buf.len {
        if buf[i] == old {
            buf[i] = with;
        }
    }
}
