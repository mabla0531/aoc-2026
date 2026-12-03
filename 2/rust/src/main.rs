use std::ops::Sub;

#[repr(u8)]
#[derive(Clone, Copy)]
pub enum Instruction {
    R = 0,
    O = 1,
    Y = 2,
    G = 3,
    B = 4,
    V = 5,
}

impl Sub<Instruction> for Instruction {
    type Output = i16;

    fn sub(self, rhs: Instruction) -> Self::Output {
        self as i16 - rhs as i16
    }
}

impl Instruction {
    pub fn try_from_instruction_byte(b: u8) -> Option<Self> {
        match b {
            b'r' => Some(Self::R),
            b'o' => Some(Self::O),
            b'y' => Some(Self::Y),
            b'g' => Some(Self::G),
            b'b' => Some(Self::B),
            b'v' => Some(Self::V),
            _ => None,
        }
    }

    pub fn try_from_id_byte(b: u8) -> Option<Self> {
        match b {
            0 => Some(Self::R),
            1 => Some(Self::O),
            2 => Some(Self::Y),
            3 => Some(Self::G),
            4 => Some(Self::B),
            5 => Some(Self::V),
            _ => None,
        }
    }
}

fn main() {
    let instructions = std::fs::read("../input.txt")
        .expect("HEY! put that file back!")
        .into_iter()
        .filter_map(Instruction::try_from_instruction_byte)
        .collect::<Vec<_>>();

    let mut travel_distance = 0;
    let mut prev_instruction = Instruction::R;
    for instruction in instructions.iter() {
        let step_amount = *instruction - prev_instruction;
        let step_amount = if step_amount < 1 {
            step_amount + 6
        } else {
            step_amount
        };
        travel_distance += step_amount;
        prev_instruction = *instruction;
    }

    println!("Unoptimized program traveled {}", travel_distance);

    let mut instruction_counts: [usize; 6] = [0; 6];
    for instruction in instructions.iter() {
        instruction_counts[*instruction as usize] += 1;
    }

    let mut travel_distance = 0;
    let mut prev_instruction = Instruction::R;
    for _ in 0..1012 {
        let mut best = 0;
        let mut best_dist = 0;
        for (ins_count, idx) in instruction_counts.iter().zip(0_i16..6_i16) {
            if *ins_count == 0 {
                continue;
            }
            let mut dist = idx - prev_instruction as i16;
            if dist < 1 {
                dist += 6;
            }
            if dist > best_dist {
                best = idx as u8;
                best_dist = dist;
            }
        }
        travel_distance += best_dist;
        prev_instruction = Instruction::try_from_id_byte(best).unwrap(); // idc
        instruction_counts[best as usize] -= 1;
    }

    println!("Optimized program traveled {}", travel_distance);
}
