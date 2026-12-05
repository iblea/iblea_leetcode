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
#include <stack>

using namespace std;


/*
https://leetcode.com/problems/resulting-string-after-adjacent-removals/
 Medium | 3561. Resulting String After Adjacent Removals

You are given a string s consisting of lowercase English letters.
You must repeatedly perform the following operation while the string s has at least two consecutive characters:
	* Remove the leftmost pair of adjacent characters in the string that are consecutive in the alphabet, in either order (e.g., 'a' and 'b', or 'b' and 'a').
	* Shift the remaining characters to the left to fill the gap.
Return the resulting string after no more operations can be performed.
Note: Consider the alphabet as circular, thus 'a' and 'z' are consecutive.

󰛨 Example 1:
Input: s = "abc"
Output: "c"
Explanation:
	* Remove "ab" from the string, leaving "c" as the remaining string.
	* No further operations are possible. Thus, the resulting string after all possible removals is "c".

󰛨 Example 2:
Input: s = "adcb"
Output: ""
Explanation:
	* Remove "dc" from the string, leaving "ab" as the remaining string.
	* Remove "ab" from the string, leaving "" as the remaining string.
	* No further operations are possible. Thus, the resulting string after all possible removals is "".

󰛨 Example 3:
Input: s = "zadb"
Output: "db"
Explanation:
	* Remove "za" from the string, leaving "db" as the remaining string.
	* No further operations are possible. Thus, the resulting string after all possible removals is "db".

 Constraints:
	* 1 <= s.length <= 10^5
	* s consists only of lowercase English letters.


영어 소문자로 구성된 문자열 s가 주어집니다.
문자열 s에 알파벳상 연속된 두 문자가 인접해 있는 동안, 다음 연산을 반복해서 수행해야 합니다:
	* 문자열에서 서로 인접하면서 알파벳상 연속된 두 문자 쌍 중 가장 왼쪽에 있는 쌍을 제거합니다. 두 문자의 순서는 상관없습니다(예: 'a'와 'b', 또는 'b'와 'a').
	* 남은 문자들을 왼쪽으로 이동시켜 빈자리를 채웁니다.
더 이상 연산을 수행할 수 없을 때의 결과 문자열을 반환합니다.
참고: 알파벳은 원형으로 간주하므로 'a'와 'z'도 연속된 문자입니다.

󰛨 예제 1:
입력: s = "abc"
출력: "c"
설명:
	* 문자열에서 "ab"를 제거하면 "c"가 남습니다.
	* 더 이상 수행할 수 있는 연산이 없습니다. 따라서 가능한 모든 제거를 마친 후의 결과 문자열은 "c"입니다.

󰛨 예제 2:
입력: s = "adcb"
출력: ""
설명:
	* 문자열에서 "dc"를 제거하면 "ab"가 남습니다.
	* 문자열에서 "ab"를 제거하면 ""가 남습니다.
	* 더 이상 수행할 수 있는 연산이 없습니다. 따라서 가능한 모든 제거를 마친 후의 결과 문자열은 ""입니다.

󰛨 예제 3:
입력: s = "zadb"
출력: "db"
설명:
	* 문자열에서 "za"를 제거하면 "db"가 남습니다.
	* 더 이상 수행할 수 있는 연산이 없습니다. 따라서 가능한 모든 제거를 마친 후의 결과 문자열은 "db"입니다.

 제약 조건:
	* 1 <= s.length <= 10^5
	* s는 영어 소문자로만 구성됩니다.


 */

// @leet start
class Solution {
public:
    string resultingString(string s) {
        // 문자열 -> 아스키 코드 리스트 변환
        vector<int> ascii(s.begin(), s.end());
        stack<int> st;
        for (size_t i = 0; i < ascii.size(); i++) {
            if (st.empty()) {
                st.push(ascii[i]);
                continue;
            }
            int top = st.top();
            if (abs(top - ascii[i]) == 1 || abs(top - ascii[i]) == 25) {
                st.pop();
            } else {
                st.push(ascii[i]);
            }
        }

        // 스택 -> 문자열 변환 (top부터 꺼내지므로 뒤집어서 원래 순서 복원)
        string result;
        while (!st.empty()) {
            result.push_back((char)st.top());
            st.pop();
        }
        reverse(result.begin(), result.end());
        return result;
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
    EXPECT_EQ(this->s.resultingString("abc"), "c");
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.resultingString("adcb"), "");
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.resultingString("zadb"), "db");
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
