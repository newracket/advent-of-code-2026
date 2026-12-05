use std::{cmp::min, collections::HashSet, fs, time::Instant};

// const INPUT_PATH: &str = "test";
const INPUT_PATH: &str = "input";

fn main() {
    let text: String = fs::read_to_string(INPUT_PATH).unwrap();
    let lines: Vec<&str> = text.lines().collect();

    let start = Instant::now();
    println!("Part 1: {}", part1(lines.clone()));
    println!("Part 2: {}", part2(lines.clone()));
    println!("Time Elapsed: {}ms", start.elapsed().as_millis());
}

fn part1(map: Vec<&str>) -> usize {
    let mut trees: HashSet<(usize, usize)> = HashSet::new();
    for i in 0..map.len() {
        let line = map.get(i).unwrap();
        for j in 0..line.len() {
            if line.chars().nth(j).unwrap() == '#' {
                trees.insert((i, j));
            }
        }
    }

    let mut total_squares: usize = 0;
    for i in 0..map.len() {
        for j in 0..map.get(i).unwrap().len() {
            for side_len in 1..(min(i, j) + 1) {
                if trees.contains(&(i, j))
                    && trees.contains(&(i - side_len, j))
                    && trees.contains(&(i, j - side_len))
                    && trees.contains(&(i - side_len, j - side_len))
                {
                    total_squares += 1;
                }
            }
        }
    }

    total_squares
}

fn part2(map: Vec<&str>) -> usize {
    let grid: Vec<&[u8]> = map.iter().map(|line| line.as_bytes()).collect();
    let mut squares: HashSet<[(i32, i32); 4]> = HashSet::new();

    // O(n^4) lol, but it works
    for i in 0..grid.len() as i32 {
        for j in 0..grid[i as usize].len() as i32 {
            for side_len in 1..=i + j {
                for left_offset in 0..=side_len + 1 {
                    let up_offset = side_len - left_offset;
                    let bottom_right = (i, j);
                    let bottom_left = (bottom_right.0 - up_offset, bottom_right.1 - left_offset);
                    let top_left = (bottom_left.0 - left_offset, bottom_left.1 + up_offset);
                    let top_right = (top_left.0 + up_offset, top_left.1 + left_offset);
                    let mut points = [top_left, top_right, bottom_left, bottom_right];

                    if check_square(&grid, points) {
                        points.sort();
                        squares.insert(points);
                    }
                }
            }
        }
    }

    squares.len()
}

fn check_square(grid: &Vec<&[u8]>, points: [(i32, i32); 4]) -> bool {
    let num_rows = grid.len() as i32;
    let num_cols = grid[0].len() as i32;

    for (i, j) in points {
        // point is out of bounds
        if i < 0 || i >= num_rows || j < 0 || j >= num_cols {
            return false;
        }

        // point is not a tree
        if grid[i as usize][j as usize] != b'#' {
            return false;
        }
    }

    true
}
