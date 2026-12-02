let r = 0
let o = 1
let y = 2
let g = 3
let b = 4
let v = 5

let char_to_idx char =
    match char with
    | 'r' -> r
    | 'o' -> o
    | 'y' -> y
    | 'g' -> g
    | 'b' -> b
    | 'v' -> v
    | _ -> 0

let buf = Bytes.create 1012
let len = In_channel.with_open_bin "../input.txt" (fun ic ->
    In_channel.input ic buf 0 1012)

let instructions = Array.init 1012 (fun c -> char_to_idx (Bytes.get buf c))

let travel_distance = ref 0
let prev_instruction = ref r

let () =
    for i = 0 to 1012 - 1 do
        let step_amount = instructions.(i) - !prev_instruction in
        let step_amount = if step_amount < 1 then step_amount + 6 else step_amount in
        travel_distance := !travel_distance + step_amount;
        prev_instruction := instructions.(i)
    done

let () = Printf.printf "Unoptimized program traveled %d\n" !travel_distance

(* fastest path algo *)

let instruction_counts = Array.make 6 0
(* add instructions *)
let () = Array.iter (fun i -> instruction_counts.(i) <- instruction_counts.(i) + 1) instructions

let dist prev j =
    let d = j - prev in
    if d < 1 then d + 6 else d

let best_move counts prev =
    let step (best, best_dist) j =
        if counts.(j) = 0 then (best, best_dist)
        else
            let d = dist prev j in
            if d > best_dist then (j, d) else (best, best_dist)
        in
        List.fold_left step (0, 0) [0; 1; 2; 3; 4; 5]

let rec run n prev counts total =
    if n = 0 then total
    else
        let best, d = best_move counts prev in
        let counts =
            Array.mapi (fun i c -> if i = best then c - 1 else c) counts
        in
        run (n - 1) best counts (total + d)

let () =
    let travel_distance =
        run (Array.length instructions) 0 instruction_counts 0
    in
    Printf.printf "Optimized program traveled %d\n" travel_distance
