use std::collections::BTreeSet;

// BY THE WAY, THIS IS EXTREMELY FUCKING SLOW

fn main() {
    println!("{}", std::fs::read("../input.txt")
        .map(|input| {
            Some(
                input
                    .chunks(4)
                    .map(|chunk| 
                        (chunk[0] - b'0') as u16 * 100
                            + (chunk[1] - b'0') as u16 * 10
                            + (chunk[2] - b'0') as u16
                    )
                    .fold(vec![0_u16; 1000], |mut counts, n| {
                            counts[n as usize] += 1; counts
                    })
                    .into_iter()
                    .enumerate()
                    .filter(|(_, v)| *v > 0)
                    .map(|(v, k)| (k, v))
                    .collect::<BTreeSet<_>>(),
            )
            .map(|sorted| {
                (
                    sorted.iter().take(3).map(|&(_, i)| i).collect::<Vec<_>>(),
                    sorted
                        .iter()
                        .rev()
                        .take(3)
                        .map(|&(_, i)| i)
                        .collect::<Vec<_>>(),
                )
            })
            .map(|(smallest, largest)| {
                (
                    (smallest.clone(), smallest.iter().product::<usize>()),
                    (largest.clone(), largest.iter().product::<usize>()),
                )
            })
            .map(
                |((smallest, smallest_product), (largest, largest_product))| {
                    format!(
                        "Most common 3: {}\nLeast common 3: {}\nMost common 3 product: {}\nLeast common 3 product: {}",
                        largest.iter().map(usize::to_string).collect::<Vec<_>>().join(", "),
                        smallest.iter().map(usize::to_string).collect::<Vec<_>>().join(", "),
                        largest_product,
                        smallest_product
                    )
                },
            )
            .unwrap()
        })
        .expect("Where input file go"));
}
