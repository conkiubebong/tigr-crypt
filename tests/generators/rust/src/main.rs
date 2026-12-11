use std::io::{BufRead, BufReader};
fn unhex(s: &str) -> Vec<u8> { (0..s.len()).step_by(2).map(|i| u8::from_str_radix(&s[i..i+2], 16).unwrap()).collect() }
fn main() {
    let f = std::fs::File::open(std::env::args().nth(1).unwrap()).unwrap();
    let (mut ok, mut bad, mut skipped) = (0, 0, 0);
    for line in BufReader::new(f).lines() {
        let line = line.unwrap();
        let p: Vec<&str> = line.split('\t').collect();
        let pw = unhex(p[0]);
        let want = p[2];
        let pws = match String::from_utf8(pw) { Ok(s) => s, Err(_) => { skipped += 1; continue } };
        if want.starts_with("$y$") || pws.len() > 72 && want.starts_with("$2") { skipped += 1; continue; }
        let good = if want.starts_with("$1$") { pwhash::md5_crypt::verify(&pws, want) }
            else if want.starts_with("$5$") { pwhash::sha256_crypt::verify(&pws, want) }
            else if want.starts_with("$6$") { pwhash::sha512_crypt::verify(&pws, want) }
            else { pwhash::bcrypt::verify(&pws, want) };
        if good { ok += 1 } else { bad += 1; println!("MISMATCH {}", want); }
    }
    println!("ok {} mismatch {} skipped {}", ok, bad, skipped);
}
