let width = 141
let height = 141

let index_of row col = row * width + col


let buffer =
    let data = In_channel.with_open_bin "../input.txt" In_channel.input_all in
    data
    |> String.to_seq
    |> Seq.filter (fun c -> c <> '\n' && c <> '\r')
    |> Array.of_seq

let count = ref 0

let () = for start = 0 to (width * height) - 1 do
    if buffer.(start) == '#' then
        let row = start / width in
        let col = start mod width in

        for step_right = 1 to (width - col) - 1 do
            if step_right + row < height then
                let max_step_down = min col (height - 1 - row - step_right) in

                for step_down = 0 to max_step_down do
                    let first_edge_end = index_of (row + step_down) (col + step_right) in
                    let second_edge_end = index_of (row + step_right) (col - step_down) in
                    let opposite_corner = index_of (row + step_right + step_down) (col + step_right - step_down) in
                    if buffer.(first_edge_end) == '#' && buffer.(second_edge_end) == '#' && buffer.(opposite_corner) == '#' then
                        count := !count + 1
                done
        done
done

let () = Printf.printf "Counted %d squares\n" !count
