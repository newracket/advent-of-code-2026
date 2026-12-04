use std::{collections::HashMap, fs};

// const INPUT_PATH: &str = "test";
const INPUT_PATH: &str = "input";
const WAYPOINTS: &str = "roygbv";

fn main() {
    let program = fs::read_to_string(INPUT_PATH).unwrap();
    println!("{}", part1(program.clone()));
    println!("{}", part2(program.clone()));
}

fn part1(program: String) -> usize {
    let mut total_move: usize = 0;
    let mut pointer: usize = 0;

    for waypoint in program.chars() {
        total_move += move_pointer(&mut pointer, waypoint);
    }

    total_move
}

fn part2(program: String) -> usize {
    let mut counts: HashMap<char, usize> = HashMap::new();
    for waypoint in program.chars() {
        if !counts.contains_key(&waypoint) {
            counts.insert(waypoint, 1);
        } else {
            counts.insert(waypoint, counts.get(&waypoint).unwrap() + 1);
        }
    }

    let mut total_move: usize = 0;
    let mut pointer: usize = 0;
    let mut distance = 0;
    while counts.len() > 0 {
        let waypoint = WAYPOINTS.chars().nth(pointer).unwrap();
        if counts.contains_key(&waypoint) {
            total_move += (WAYPOINTS.len() - distance)
                + WAYPOINTS.len() * (counts.remove(&waypoint).unwrap() - 1);
            distance = 0;
        }

        pointer = (pointer + WAYPOINTS.len() - 1) % WAYPOINTS.len();
        distance += 1;
    }

    total_move
}

fn move_pointer(pointer: &mut usize, move_to: char) -> usize {
    let mut curr_move: usize = 0;
    loop {
        curr_move += 1;
        *pointer = (*pointer + 1) % WAYPOINTS.len();

        if WAYPOINTS.chars().nth(*pointer).unwrap() == move_to {
            break;
        }
    }

    curr_move
}
