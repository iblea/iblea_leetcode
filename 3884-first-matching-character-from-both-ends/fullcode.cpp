#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <array>
#include <any>

using namespace std;


/*
https://leetcode.com/problems/first-matching-character-from-both-ends/
3884. | Easy | First Matching Character From Both Ends

You are given a string s of length n consisting of lowercase English letters.
Return the smallest index i such that s[i] == s[n - i - 1].
If no such index exists, return -1.

󰛨 Example 1:
Input: s = "abcacbd"
Output: 1
Explanation:
At index i = 1, s[1] and s[5] are both 'b'.
No smaller index satisfies the condition, so the answer is 1.

󰛨 Example 2:
Input: s = "abc"
Output: 1
Explanation:
At index i = 1, the two compared positions coincide, so both characters are 'b'.
No smaller index satisfies the condition, so the answer is 1.

󰛨 Example 3:
Input: s = "abcdab"
Output: -1
Explanation:
For every index i, the characters at positions i and n - i - 1 are different.
Therefore, no valid index exists, so the answer is -1.

 Constraints:
	* 1 <= n == s.length <= 100
	* s consists of lowercase English letters.


영어 소문자로 이루어진 길이 n의 문자열 s가 주어집니다.
s[i] == s[n - i - 1]을 만족하는 가장 작은 인덱스 i를 반환하세요.
그러한 인덱스가 존재하지 않으면 -1을 반환하세요.

󰛨 예제 1:
입력: s = "abcacbd"
출력: 1
설명:
인덱스 i = 1에서 s[1]과 s[5]는 모두 'b'입니다.
이보다 작은 인덱스 중 조건을 만족하는 것은 없으므로, 답은 1입니다.

󰛨 예제 2:
입력: s = "abc"
출력: 1
설명:
인덱스 i = 1에서는 비교하는 두 위치가 서로 같으므로, 두 문자 모두 'b'입니다.
이보다 작은 인덱스 중 조건을 만족하는 것은 없으므로, 답은 1입니다.

󰛨 예제 3:
입력: s = "abcdab"
출력: -1
설명:
모든 인덱스 i에 대해 위치 i와 n - i - 1의 문자가 서로 다릅니다.
따라서 유효한 인덱스가 존재하지 않으므로, 답은 -1입니다.

 제약 조건:
	* 1 <= n == s.length <= 100
	* s는 영어 소문자로만 이루어져 있습니다.
 */

// @leet start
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
// @leet end


#define CLASS_NAME gtest_template

class CLASS_NAME: public ::testing::Test {
private:
    clock_t t0;
    clock_t t1;
public:
    Solution s;
protected:
    CLASS_NAME() { this->s = Solution(); }
    ~CLASS_NAME() override { }

    void SetUp() override { set_start_time(); }
    void TearDown() override { set_end_time(); get_duration_time(); }

    void set_start_time() {
        this->t0 = clock(); // or gettimeofday or whatever
    }
    void set_end_time() {
        this->t1 = clock(); // or gettimeofday or whatever
    }

    // 시간 관련 체크
    void get_duration_time() {
        double elapsedSec = (double)(this->t1 - this->t0) / (double)1000000;
        double elapsedMS = (double)(this->t1 - this->t0) / (double)1000;

        cout << setprecision(3) << fixed << endl << "Duration of Times : ";
        cout << elapsedMS << "ms, " << elapsedSec << "sec" << endl << endl;
    }
};

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.firstMatchingIndex("abcacbd"), 1);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.firstMatchingIndex("abc"), 1);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.firstMatchingIndex("abcdab"), -1);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
