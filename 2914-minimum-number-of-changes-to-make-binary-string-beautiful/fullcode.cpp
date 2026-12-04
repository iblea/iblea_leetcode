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
https://leetcode.com/problems/minimum-number-of-changes-to-make-binary-string-beautiful/
Medium | 2914. Minimum Number of Changes to Make Binary String Beautiful

You are given a 0-indexed binary string s having an even length.
A string is beautiful if it's possible to partition it into one or more substrings such that:
	* Each substring has an even length.
	* Each substring contains only 1's or only 0's.
You can change any character in s to 0 or 1.
Return the minimum number of changes required to make the string s beautiful.

󰛨 Example 1:
	│ Input: s = "1001"
	│ Output: 2
	│ Explanation: We change s[1] to 1 and s[3] to 0 to get string "1100".
	│ It can be seen that the string "1100" is beautiful because we can partition it into "11|00".
	│ It can be proven that 2 is the minimum number of changes needed to make the string beautiful.

󰛨 Example 2:
	│ Input: s = "10"
	│ Output: 1
	│ Explanation: We change s[1] to 1 to get string "11".
	│ It can be seen that the string "11" is beautiful because we can partition it into "11".
	│ It can be proven that 1 is the minimum number of changes needed to make the string beautiful.

󰛨 Example 3:
	│ Input: s = "0000"
	│ Output: 0
	│ Explanation: We don't need to make any changes as the string "0000" is beautiful already.

 Constraints:
	* 2 <= s.length <= 10^5
	* s has an even length.
	* s[i] is either '0' or '1'.


인덱스가 0부터 시작하고 길이가 짝수인 이진 문자열 s가 주어집니다.
다음 조건을 만족하도록 하나 이상의 부분 문자열로 분할할 수 있다면, 그 문자열은 아름다운 문자열입니다:
	* 각 부분 문자열의 길이는 짝수입니다.
	* 각 부분 문자열은 1로만 이루어지거나 0으로만 이루어져 있습니다.
s의 임의의 문자를 0 또는 1로 변경할 수 있습니다.
문자열 s를 아름다운 문자열로 만들기 위해 필요한 최소 변경 횟수를 반환하세요.

󰛨 예제 1:
	│ 입력: s = "1001"
	│ 출력: 2
	│ 설명: s[1]을 1로, s[3]을 0으로 변경하여 문자열 "1100"을 얻습니다.
	│ 문자열 "1100"은 "11|00"으로 분할할 수 있으므로 아름다운 문자열임을 알 수 있습니다.
	│ 문자열을 아름다운 문자열로 만들기 위해 필요한 최소 변경 횟수가 2임을 증명할 수 있습니다.

󰛨 예제 2:
	│ 입력: s = "10"
	│ 출력: 1
	│ 설명: s[1]을 1로 변경하여 문자열 "11"을 얻습니다.
	│ 문자열 "11"은 "11"로 분할할 수 있으므로 아름다운 문자열임을 알 수 있습니다.
	│ 문자열을 아름다운 문자열로 만들기 위해 필요한 최소 변경 횟수가 1임을 증명할 수 있습니다.

󰛨 예제 3:
	│ 입력: s = "0000"
	│ 출력: 0
	│ 설명: 문자열 "0000"은 이미 아름다운 문자열이므로 변경할 필요가 없습니다.

 제약 조건:
	* 2 <= s.length <= 10^5
	* s의 길이는 짝수입니다.
	* s[i]는 '0' 또는 '1'입니다.


*/

// @leet start
class Solution {
public:
    int minChanges(string s) {
        int cnt = 0;
        for (int i = 0; i < s.size(); i += 2) {
            if (s[i] != s[i + 1]) {
                cnt++;
            }
        }
        return cnt;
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
    EXPECT_EQ(this->s.minChanges("1001"), 2);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minChanges("10"), 1);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minChanges("0000"), 0);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
