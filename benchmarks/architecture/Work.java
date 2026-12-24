import java.nio.file.*;
import java.util.Arrays;
public class Work {
    public static void main(String[] args) throws Exception {
        switch(args[0]) {
        case "matrix": {
            int n=args.length>1?Integer.parseInt(args[1]):160;
            int[] a=new int[n*n], b=new int[n*n], c=new int[n*n];
            for(int i=0;i<n*n;i++){a[i]=i%7;b[i]=i%5;}
            for(int i=0;i<n;i++) for(int k=0;k<n;k++) for(int j=0;j<n;j++)
                c[i*n+j]+=a[i*n+k]*b[k*n+j];
            System.out.println(Arrays.stream(c).sum());
            break;
        }
        case "graph": {
            int n=args.length>1?Integer.parseInt(args[1]):100000;
            int[] o=new int[n+1],e=new int[2*n],d=new int[n],q=new int[n];
            for(int i=0;i<n;i++){o[i]=2*i;e[2*i]=(i+1)%n;e[2*i+1]=(i*97+5)%n;d[i]=-1;}
            o[n]=2*n;d[0]=0;
            int t=1;
            for(int h=0;h<t;h++){
                int u=q[h];
                for(int p=o[u];p<o[u+1];p++){
                    int v=e[p];
                    if(d[v]<0){d[v]=d[u]+1;q[t++]=v;}
                }
            }
            System.out.println(t+Arrays.stream(d).sum());
            break;
        }
        default:
            byte[] data=Files.readAllBytes(Path.of(args[1]));
            boolean inside=false;
            int words=0,chars=0;
            for(byte c:data){
                boolean w=c!=32 && (c<9 || c>13);
                if(w && !inside)words++;
                inside=w;
                if((c&192)!=128)chars++;
            }
            if(args[0].equals("report")) System.out.println(words+" "+data.length+" "+chars);
            else System.out.println(words);
        }
    }
}
