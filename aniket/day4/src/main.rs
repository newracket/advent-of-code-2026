use std::{fs, time::Instant};

// const INPUT_PATH: &str = "test";
const INPUT_PATH: &str = "input";

fn main() {
    let text: String = fs::read_to_string(INPUT_PATH).unwrap();
    let barcodes: Vec<&str> = text.lines().collect();

    let now = Instant::now();
    println!(
        "Part 1: {}",
        part1(barcodes.iter().map(|line| line.as_bytes()).collect())
    );
    println!(
        "Part 2: {}",
        part2(
            &barcodes
                .iter()
                .flat_map(|line| line.as_bytes().to_vec())
                .collect::<Vec<u8>>()
        )
    );
    println!("Time Elapsed: {}ms", now.elapsed().as_millis());
}

fn part1(barcodes: Vec<&[u8]>) -> usize {
    let mut total_instructions: usize = 0;
    for barcode in barcodes {
        for i in 1..=barcode.len() {
            let mut print = barcode[..i].to_vec();
            if check_print(barcode, &mut print) {
                total_instructions += i;
                break;
            }
        }
    }

    total_instructions
}

fn part2(barcode: &[u8]) -> usize {
    let mut total_instructions: usize = 0;
    for i in 1..=barcode.len() {
        let mut print = barcode[..i].to_vec();
        if check_print(barcode, &mut print) {
            total_instructions += i;
            break;
        }
    }

    total_instructions
}

fn check_print(barcode: &[u8], print: &mut [u8]) -> bool {
    let mut right: usize = 0;
    for left in 0..barcode.len() {
        if print[right] == b'?' && barcode[left] != b'?' {
            print[right] = barcode[left]
        } else if barcode[left] != b'?' && barcode[left] != print[right] {
            return false;
        }

        right = (right + 1) % print.len()
    }

    true
}
