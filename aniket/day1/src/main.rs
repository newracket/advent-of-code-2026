use std::{
    cmp::Reverse,
    collections::{BinaryHeap, HashMap},
    fs,
};

// const INPUT_PATH: &str = "test";
const INPUT_PATH: &str = "input";

fn main() {
    let content = fs::read_to_string(INPUT_PATH).unwrap();
    let ids: Vec<i32> = content
        .lines()
        .map(|line| line.parse::<i32>().unwrap())
        .collect();

    println!("Part 1: {}", part1(ids.clone()));
    println!("Part 2: {}", part2(ids.clone()));
}

fn part1(ids: Vec<i32>) -> i32 {
    let mut counts: HashMap<i32, i32> = HashMap::new();
    for id in ids {
        if !counts.contains_key(&id) {
            counts.insert(id, 1);
        } else {
            counts.insert(id, counts.get(&id).unwrap() + 1);
        }
    }

    let mut heap: BinaryHeap<(i32, i32)> = BinaryHeap::new();
    for (id, count) in counts {
        heap.push((count, id));
    }

    let x = heap.pop().expect("Heap should have one value").1;
    let y = heap.pop().expect("Heap should have two values").1;
    let z = heap.pop().expect("Heap should have three values").1;
    let answer = x * y * z;

    answer
}

fn part2(ids: Vec<i32>) -> i32 {
    let mut counts: HashMap<i32, i32> = HashMap::new();
    for id in ids {
        if !counts.contains_key(&id) {
            counts.insert(id, 1);
        } else {
            counts.insert(id, counts.get(&id).unwrap() + 1);
        }
    }

    let mut heap: BinaryHeap<Reverse<(i32, i32)>> = BinaryHeap::new();
    for (id, count) in counts {
        heap.push(Reverse((count, id)));
    }

    let x = heap.pop().expect("Heap should have one value").0.1;
    let y = heap.pop().expect("Heap should have two values").0.1;
    let z = heap.pop().expect("Heap should have three values").0.1;
    let answer = x * y * z;

    answer
}
