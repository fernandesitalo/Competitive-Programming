import java.io.*;
import java.util.*;
import java.math.*;

class Main{
	public static void main(String[] args) throws Exception
	{
		//System.setIn(new FileInputStream(new File("in")));
		
		BigInteger fib[] = new BigInteger[600];
		fib[0] = BigInteger.ZERO;
		fib[1] = BigInteger.ONE;
			
		for(int i = 2 ; i < 600 ; i++)	{
			fib[i] = fib[i-2].add(fib[i-1]);
		}
		
		Scanner sc = new Scanner(System.in);
		
		while(true){
			BigInteger a = sc.nextBigInteger();
			BigInteger b = sc.nextBigInteger();
			
			if(a.compareTo(BigInteger.ZERO) == 0 && b.compareTo(BigInteger.ZERO) == 0 ) 
				break;
			
			int ans = 0;
			for(int i = 2 ; i < 600 ; ++i){
				if(fib[i].compareTo(a) >= 0 && fib[i].compareTo(b) <= 0){
					ans++;
				}
			}
			System.out.println(ans);			
		}		
	}
}
