class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long low = 1;
        long long high = 2e9;

        long long lcmAB = lcm(a, b);
        long long lcmAC = lcm(a, c);
        long long lcmBC = lcm(b, c);
        long long lcmABC = lcm(lcmAB, c);

        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long uglyCount = countUglyNumbers(
                mid, a, b, c, lcmAB, lcmAC, lcmBC, lcmABC
            );

            if (uglyCount >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }

private:
    long long countUglyNumbers(
        long long limit,
        long long a,
        long long b,
        long long c,
        long long lcmAB,
        long long lcmAC,
        long long lcmBC,
        long long lcmABC
    ) {
        return limit / a
             + limit / b
             + limit / c
             - limit / lcmAB
             - limit / lcmAC
             - limit / lcmBC
             + limit / lcmABC;
    }

    long long gcd(long long x, long long y) {
        while (y != 0) {
            long long remainder = x % y;
            x = y;
            y = remainder;
        }
        return x;
    }

    long long lcm(long long x, long long y) {
        return x / gcd(x, y) * y;
    }
};