let n = int_of_string Sys.argv.(1)
let a = Array.init (n*n) (fun i -> i mod 7)
let b = Array.init (n*n) (fun i -> i mod 5)
let c = Array.make (n*n) 0
let () =
  for i = 0 to n-1 do
    for k = 0 to n-1 do
      for j = 0 to n-1 do
        c.(i*n+j) <- c.(i*n+j) + a.(i*n+k) * b.(k*n+j)
      done
    done
  done;
  print_endline (string_of_int (Array.fold_left (+) 0 c))
