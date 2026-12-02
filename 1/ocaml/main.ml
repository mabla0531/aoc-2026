let count_nums filename =
    let counts = Array.make 1000 0 in
    In_channel.with_open_bin filename (fun ic ->
        let buf = Bytes.create 3 in
        for _ = 1 to 2018 do
            ignore (In_channel.really_input ic buf 0 3); (* read 3 bytes *)
            ignore (In_channel.input_char ic);           (* skip \n *)
            let idx = (Char.code (Bytes.get buf 0) - Char.code '0') * 100 +
                      (Char.code (Bytes.get buf 1) - Char.code '0') * 10 +
                      (Char.code (Bytes.get buf 2) - Char.code '0') in
            counts.(idx) <- counts.(idx) + 1
        done);
    counts

let counts = count_nums "../input.txt"

let find_extremes counts =
    let largest = Array.make 3 0 in
    let smallest = Array.make 3 0 in
    let largest_counts = Array.make 3 0 in
    let smallest_counts = Array.make 3 max_int in

    for i = 0 to 999 do
        (* largest *)
        if counts.(i) <> 0 then begin
            if counts.(i) > largest_counts.(0) then begin
                largest_counts.(2) <- largest_counts.(1);
                largest.(2) <- largest.(1);
                largest_counts.(1) <- largest_counts.(0);
                largest.(1) <- largest.(0);
                largest_counts.(0) <- counts.(i);
                largest.(0) <- i;
            end else if counts.(i) > largest_counts.(1) then begin
                largest_counts.(2) <- largest_counts.(1);
                largest.(2) <- largest.(1);
                largest_counts.(1) <- counts.(i);
                largest.(1) <- i
            end else if counts.(i) > largest_counts.(2) then begin
                largest_counts.(2) <- counts.(i);
                largest.(2) <- i
            end;

            (* smallest *)
            if counts.(i) <> 0 then begin
                if counts.(i) < smallest_counts.(0) then begin
                    smallest_counts.(2) <- smallest_counts.(1);
                    smallest.(2) <- smallest.(1);
                    smallest_counts.(1) <- smallest_counts.(0);
                    smallest.(1) <- smallest.(0);
                    smallest_counts.(0) <- counts.(i);
                    smallest.(0) <- i;
                end else if counts.(i) < smallest_counts.(1) then begin
                    smallest_counts.(2) <- smallest_counts.(1);
                    smallest.(2) <- smallest.(1);
                    smallest_counts.(1) <- counts.(i);
                    smallest.(1) <- i
                end else if counts.(i) < smallest_counts.(2) then begin
                    smallest_counts.(2) <- counts.(i);
                    smallest.(2) <- i
                end
            end
        end
    done;

    (largest, smallest, largest_counts, smallest_counts)

let print_extremes counts =
    let largest, smallest, largest_counts, smallest_counts = find_extremes counts in
    Printf.printf "Most common 3: %d, %d, %d\n" largest.(0) largest.(1) largest.(2);
    Printf.printf "Least common 3: %d, %d, %d\n" smallest.(0) smallest.(1) smallest.(2);
    Printf.printf "Largest 3 counts: %d, %d, %d\n" largest_counts.(0) largest_counts.(1) largest_counts.(2);
    Printf.printf "Smallest 3 counts: %d, %d, %d\n" smallest_counts.(0) smallest_counts.(1) smallest_counts.(2);
    Printf.printf "Most common 3 product: %d\n" (largest.(0) * largest.(1) * largest.(2));
    Printf.printf "Least common 3 product: %d\n" (smallest.(0) * smallest.(1) * smallest.(2));
    ()

let () =
    let counts = count_nums "../input.txt" in
    print_extremes counts
