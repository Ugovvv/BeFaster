with Ada.Text_IO; with Ada.Command_Line;
procedure Matrix is
   N : constant Integer := Integer'Value(Ada.Command_Line.Argument(1));
   type Buffer is array (0 .. N*N-1) of Integer;
   A, B, C : Buffer := (others => 0);
   Sum : Integer := 0;
begin
   for I in A'Range loop
      A(I) := I mod 7;
      B(I) := I mod 5;
   end loop;
   for I in 0 .. N-1 loop
      for K in 0 .. N-1 loop
         for J in 0 .. N-1 loop
            C(I*N+J) := C(I*N+J) + A(I*N+K)*B(K*N+J);
         end loop;
      end loop;
   end loop;
   for X of C loop
      Sum := Sum + X;
   end loop;
   Ada.Text_IO.Put_Line(Integer'Image(Sum));
end Matrix;
