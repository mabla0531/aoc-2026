use std::array;

fn main() {
    let input = std::fs::read("../input.txt").expect("Where input file go");
    let mut counts = array::repeat::<u16, 1000>(0);
    for i in 0..2018 {
        // 2018 being line count
        let n1 = (input[i * 4] - b'0') as u16;
        let n2 = (input[i * 4 + 1] - b'0') as u16;
        let n3 = (input[i * 4 + 2] - b'0') as u16;
        let num = n1 * 100 + n2 * 10 + n3;
        counts[num as usize] += 1;
    }

    let mut largest: [usize; 3] = [0, 0, 0];
    let mut smallest: [usize; 3] = [0, 0, 0];
    let mut largest_counts: [u16; 3] = [0, 0, 0];
    let mut smallest_counts: [u16; 3] = [u16::MAX, u16::MAX, u16::MAX];

    for (i, &count) in counts.iter().enumerate() {
        // skip irrelevant
        if count == 0 {
            continue;
        }

        // get largest
        if count > largest_counts[0] {
            largest_counts[2] = largest_counts[1];
            largest[2] = largest[1];

            largest_counts[1] = largest_counts[0];
            largest[1] = largest[0];

            largest_counts[0] = counts[i];
            largest[0] = i;
        } else if count > largest_counts[1] {
            largest_counts[2] = largest_counts[1];
            largest[2] = largest[1];

            largest_counts[1] = count;
            largest[1] = i;
        } else if count > largest_counts[2] {
            largest_counts[2] = count;
            largest[2] = i;
        }

        // get smallest
        if count < smallest_counts[0] {
            smallest_counts[2] = smallest_counts[1];
            smallest[2] = smallest[1];

            smallest_counts[1] = smallest_counts[0];
            smallest[1] = smallest[0];

            smallest_counts[0] = counts[i];
            smallest[0] = i;
        } else if count < smallest_counts[1] {
            smallest_counts[2] = smallest_counts[1];
            smallest[2] = smallest[1];

            smallest_counts[1] = count;
            smallest[1] = i;
        } else if count < smallest_counts[2] {
            smallest_counts[2] = count;
            smallest[2] = i;
        }
    }

    println!(
        "Most common 3: {}, {}, {}",
        largest[0], largest[1], largest[2]
    );
    println!(
        "Least common 3: {}, {}, {}",
        smallest[0], smallest[1], smallest[2]
    );
    println!(
        "Largest 3 counts: {}, {}, {}",
        largest_counts[0], largest_counts[1], largest_counts[2],
    );
    println!(
        "Smallest 3 counts: {}, {}, {}",
        smallest_counts[0], smallest_counts[1], smallest_counts[2],
    );
    println!(
        "Most common 3 product: {}",
        largest[0] * largest[1] * largest[2]
    );
    println!(
        "Least common 3 product: {}",
        smallest[0] * smallest[1] * smallest[2]
    );
}
