(* (this finds smallest instruction set) *)
let parse_chunk chunk =
    for candidate_len = 1 to String.length chunk do
        let slot = Array.init String.length in
    memset(slot, 0, candidate_len);
    bool ok = true;
    for (int i = 0; i < chunk_len && ok; i++) {
      if (chunk[i] == '?')
        continue;
      int slot_idx = i % candidate_len;
      if (slot[slot_idx] == 0)
        slot[slot_idx] = chunk[i];
      else if (slot[slot_idx] != chunk[i])
        ok = false;
    }
    if (ok)
      return candidate_len;
  done

