int Set(int N, int pos) {return  N = N | (1<<pos);}
int Reset(int N, int pos) {return  N = N & ~(1<<pos);}
bool Cheek(int N, int pos) {return  (bool)(N & (1<<pos));}
Left shift: n<<K; n = n*2^k
Right shift: n>>k; n = n/2^k
__builtin_popcount(x) -> returns the number of ones in the binary representation of x
__builtin_popcountll(x) -> used for long long
__builtin_parity(x) also used as __builtin_popcount

__builtin_clz -> counting the number of leading zeros
__builtin_ctz -> counting the number of trailing zeros
__builtin_clzll(x) and __builtin_ctzll(x) are used for long long

Ex 1: Compute the biggest power of 2 that is a divisor of x. Example: f(12) = 4
solution: 1 << (32 - __builtin_clz (x - 1))
EX 2: Compute the smallest power of 2 that is not smaller than x. Example: f(12) = 16
solution: 1 << (32 - __builtin_clz (x - 1)) [x>1]

Bitsets:
bitset<MAX_D> x[MAX_N];
int intersection(int i, int j) { // returns the # of common bit of 2 numbers
	return (x[i] & x[j]).count();
}
bitset<100> a(17); bitset<100> b("1010");// bitsets an be taken from int  or string
