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
https://leetcode.com/problems/replace-all-digits-with-characters/
Easy | 1844. Replace All Digits with Characters

You are given a 0-indexed string s that has lowercase English letters in its even indices and digits in its odd indices.
You must perform an operation shift(c, x), where c is a character and x is a digit, that returns the x^th character after c.
	* For example, shift('a', 5) = 'f' and shift('x', 0) = 'x'.
For every odd index i, you want to replace the digit s[i] with the result of the shift(s[i-1], s[i]) operation.
Return s after replacing all digits. It is guaranteed that shift(s[i-1], s[i]) will never exceed 'z'.
Note that shift(c, x) is not a preloaded function, but an operation to be implemented as part of the solution.

󰛨 Example 1:
	│ Input: s = "a1c1e1"
	│ Output: "abcdef"
	│ Explanation: The digits are replaced as follows:
	│ - s[1] -> shift('a',1) = 'b'
	│ - s[3] -> shift('c',1) = 'd'
	│ - s[5] -> shift('e',1) = 'f'

󰛨 Example 2:
	│ Input: s = "a1b2c3d4e"
	│ Output: "abbdcfdhe"
	│ Explanation: The digits are replaced as follows:
	│ - s[1] -> shift('a',1) = 'b'
	│ - s[3] -> shift('b',2) = 'd'
	│ - s[5] -> shift('c',3) = 'f'
	│ - s[7] -> shift('d',4) = 'h'

 Constraints:
	* 1 <= s.length <= 100
	* s consists only of lowercase English letters and digits.
	* shift(s[i-1], s[i]) <= 'z' for all odd indices i.


짝수 인덱스에는 영어 소문자가, 홀수 인덱스에는 숫자가 들어 있는 0-indexed 문자열 s가 주어집니다.
c는 문자이고 x는 숫자일 때, c 다음의 x번째 문자를 반환하는 연산 shift(c, x)를 수행해야 합니다.
	* 예를 들어, shift('a', 5) = 'f'이고 shift('x', 0) = 'x'입니다.
모든 홀수 인덱스 i에 대해, 숫자 s[i]를 shift(s[i-1], s[i]) 연산의 결과로 바꾸려고 합니다.
모든 숫자를 바꾼 후의 s를 반환하세요. shift(s[i-1], s[i])는 절대 'z'를 넘지 않음이 보장됩니다.
shift(c, x)는 미리 제공되는 함수가 아니라, 풀이의 일부로 직접 구현해야 하는 연산이라는 점에 유의하세요.

󰛨 예제 1:
	│ 입력: s = "a1c1e1"
	│ 출력: "abcdef"
	│ 설명: 숫자는 다음과 같이 바뀝니다:
	│ - s[1] -> shift('a',1) = 'b'
	│ - s[3] -> shift('c',1) = 'd'
	│ - s[5] -> shift('e',1) = 'f'

󰛨 예제 2:
	│ 입력: s = "a1b2c3d4e"
	│ 출력: "abbdcfdhe"
	│ 설명: 숫자는 다음과 같이 바뀝니다:
	│ - s[1] -> shift('a',1) = 'b'
	│ - s[3] -> shift('b',2) = 'd'
	│ - s[5] -> shift('c',3) = 'f'
	│ - s[7] -> shift('d',4) = 'h'

 제약 조건:
	* 1 <= s.length <= 100
	* s는 영어 소문자와 숫자로만 구성됩니다.
	* 모든 홀수 인덱스 i에 대해 shift(s[i-1], s[i]) <= 'z'입니다.


*/

// @leet start
class Solution {
private:
    char shift(char c, char x) {
        return c + (x - '0');
    }
public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.size(); i += 2) {
            s[i] = shift(s[i - 1], s[i]);
        }

        return s;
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
    EXPECT_EQ(this->s.replaceDigits("a1c1e1"), "abcdef");
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.replaceDigits("a1b2c3d4e"), "abbdcfdhe");
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
