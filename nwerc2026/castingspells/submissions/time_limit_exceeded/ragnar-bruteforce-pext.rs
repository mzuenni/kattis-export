// #![feature(uint_gather_scatter_bits)]
use std::{
    arch::x86_64::{_pext_u64, _popcnt64},
    io::BufRead,
};

fn main() {
    // read two integers from a line of stdin

    let mut stdin = std::io::stdin().lock().lines();
    let mut line = || stdin.next().unwrap().unwrap();
    let binding = line();
    let mut l = binding
        .split_whitespace()
        .take(2)
        .map(|s| s.parse::<usize>().unwrap());
    let n = l.next().unwrap();
    let s = l.next().unwrap();
    let mut ids = std::collections::HashMap::new();
    let binding = line();
    for (i, name) in binding.split_whitespace().enumerate() {
        ids.insert(name, s - 1 - i);
    }
    let mut people = vec![];
    for _ in 0..n {
        let x = line()
            .split_whitespace()
            .skip(1)
            .fold(0, |x, s| x | (1u64 << ids[s]));
        people.push(x);
        // eprintln!("{x:032b}");
    }
    for i in 0..n {
        let mut ans = 0;
        for j in 0..i {
            ans += win(people[i], people[j], false);
        }
        for j in i + 1..n {
            ans += win(people[i], people[j], true);
        }
        ans = ((n as u64) << 32) - ans;
        // eprintln!("ans: {ans:032b}");
        println!("{}", ans as f64 / (1u64 << 32) as f64);
    }
}

/// Probability that x wins (or ties) of y.
fn win(x: u64, y: u64, tie: bool) -> u64 {
    unsafe {
        let diff = x ^ y;
        // let diff_size = diff.count_ones();
        let diff_size = _popcnt64(diff as i64);
        // let x_wins = x.extract_bits(diff);
        let x_wins = _pext_u64(x, diff);
        let ans = (x_wins + tie as u64) << (32 - diff_size);
        // eprintln!("x: {x:032b}, y: {y:032b}, tie: {:?}, diff: {diff:032b}, diff_size: {diff_size}, x_wins: {x_wins:032b}, ans: {ans:032b}", tie as u64);
        // std::hint::black_box(ans)
        ans
    }
}
