const std = @import("std");
pub fn main() !void {
    var args=std.process.args();
    _=args.next();
    const n=try std.fmt.parseInt(usize,args.next().?,10);
    const alloc=std.heap.page_allocator;
    const a=try alloc.alloc(i32,n*n);
    const b=try alloc.alloc(i32,n*n);
    const c=try alloc.alloc(i32,n*n);
    defer alloc.free(a);
    defer alloc.free(b);
    defer alloc.free(c);
    @memset(c,0);
    for (0..n*n) |i| {a[i]=@intCast(i%7); b[i]=@intCast(i%5);}
    for (0..n) |i| {
        for (0..n) |k| {
            for (0..n) |j| {c[i*n+j]+=a[i*n+k]*b[k*n+j];}
        }
    }
    var sum:i32=0;
    for (c) |x| sum+=x;
    try std.io.getStdOut().writer().print("{d}\n",.{sum});
}
