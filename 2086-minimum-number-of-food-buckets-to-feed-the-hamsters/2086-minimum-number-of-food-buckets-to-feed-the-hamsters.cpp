class Solution {
public:
    int minimumBuckets(string hamsters) {
        int cnt = 0;
        int n = hamsters.size();
        for (int i = 0; i < n; i++) {
            if (hamsters[i] != 'H') {
                continue;
            }
            if (i + 1 < n && hamsters[i+1] == '.') {
                cnt++;
                i+=2;
                continue;
            }
            if (i > 0 && hamsters[i-1] == '.') {
                cnt++;
                continue;
            }
            return -1;
        }
        return cnt;
    }
};