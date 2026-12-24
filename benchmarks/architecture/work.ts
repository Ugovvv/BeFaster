// Executed by Node in strip-types mode. Measures cold CLI startup.
import { readFileSync } from "node:fs";
const [mode, arg] = process.argv.slice(2);
function matrix(n: number): number {
    const a = new Int32Array(n*n), b = new Int32Array(n*n), c = new Int32Array(n*n);
    for (let i=0; i<n*n; ++i) { a[i]=i%7; b[i]=i%5; }
    for (let i=0; i<n; ++i)
        for (let k=0; k<n; ++k)
            for (let j=0; j<n; ++j) c[i*n+j]+=a[i*n+k]*b[k*n+j];
    return c.reduce((x,y)=>x+y,0);
}
function graph(n: number): number {
    const o = new Int32Array(n+1), e = new Int32Array(2*n);
    const d = new Int32Array(n).fill(-1), q = new Int32Array(n);
    for(let i=0;i<n;i++){o[i]=2*i;e[2*i]=(i+1)%n;e[2*i+1]=(i*97+5)%n;}
    o[n]=2*n; d[0]=0;
    let t=1;
    for(let h=0;h<t;h++){
        const u=q[h];
        for(let p=o[u];p<o[u+1];p++){
            const v=e[p];
            if(d[v]<0){d[v]=d[u]+1;q[t++]=v;}
        }
    }
    return d.reduce((x,y)=>x+y,t);
}
if(mode==="matrix") console.log(matrix(Number(arg||160)));
else if(mode==="graph") console.log(graph(Number(arg||100000)));
else {
    const data=readFileSync(arg);
    let inside=false, words=0, chars=0;
    for(const c of data){
        const w=c!==32 && (c<9 || c>13);
        if(w && !inside) words++;
        inside=w;
        if((c&192)!==128) chars++;
    }
    if(mode==="report") console.log(words,data.length,chars);
    else console.log(words);
}
