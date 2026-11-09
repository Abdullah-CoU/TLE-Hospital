C[0][0] = 1;
for (int i = 1; i < N; i++) {
    C[i][0] = 1;
    C[i][i] = 1;
    for (int j = 1; j <= i; j++) {
        C[i][j] = (C[i - 1][j - 1] + C[i - 1][j] % MOD) % MOD;
    }
}

B[0] = 1;
for (int i = 1; i < N; i++)
{
    B[i] = 0;
    for (int j = 0; j < i; j++) {
        B[i] = (B[i] + C[i - 1][j] * B[j]) % MOD;
    }
}


A Bell Number represents the number of ways to partition a set of n distinct elements into non - empty, disjoint subsets.

In simple words, it counts how many different ways we can divide a set into groups, where:
- Every element must belong to exactly one group.
- No group can be empty.
- The order of elements inside a group does not matter.
- The order of groups does not matter.

