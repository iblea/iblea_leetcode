class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.size();
        // int n2 = n % 2 == 0 ? (n / 2) - 1 : (n / 2);

        if (n == 1) return 0;
        int n2 = (n - 1) / 2;

        for (int i = 0; i <= n2; i++) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};