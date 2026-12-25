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
https://leetcode.com/problems/bulb-switcher-ii/
Medium | 672. Bulb Switcher II

There is a room with n bulbs labeled from 1 to n that all are turned on initially, and four buttons on the wall. Each of the four buttons has a different functionality where:
	* Button 1: Flips the status of all the bulbs.
	* Button 2: Flips the status of all the bulbs with even labels (i.e., 2, 4, ...).
	* Button 3: Flips the status of all the bulbs with odd labels (i.e., 1, 3, ...).
	* Button 4: Flips the status of all the bulbs with a label j = 3k + 1 where k = 0, 1, 2, ... (i.e., 1, 4, 7, 10, ...).

You must make exactly presses button presses in total. For each press, you may pick any of the four buttons to press.
Given the two integers n and presses, return the number of different possible statuses after performing all presses button presses.

󰛨 Example 1:
	│ Input: n = 1, presses = 1
	│ Output: 2
	│ Explanation: Status can be:
	│ - [off] by pressing button 1
	│ - [on] by pressing button 2

󰛨 Example 2:
	│ Input: n = 2, presses = 1
	│ Output: 3
	│ Explanation: Status can be:
	│ - [off, off] by pressing button 1
	│ - [on, off] by pressing button 2
	│ - [off, on] by pressing button 3

󰛨 Example 3:
	│ Input: n = 3, presses = 1
	│ Output: 4
	│ Explanation: Status can be:
	│ - [off, off, off] by pressing button 1
	│ - [on, off, on] by pressing button 2
	│ - [off, on, off] by pressing button 3
	│ - [off, on, on] by pressing button 4

 Constraints:
	* 1 <= n <= 1000
	* 0 <= presses <= 1000


방 안에 1부터 n까지 번호가 붙은 전구 n개가 있고, 처음에는 모두 켜져 있습니다. 벽에는 버튼 네 개가 있으며, 각 버튼의 기능은 다음과 같이 서로 다릅니다:
	* 버튼 1: 모든 전구의 상태를 전환합니다.
	* 버튼 2: 번호가 짝수인 모든 전구의 상태를 전환합니다(즉, 2, 4, ...).
	* 버튼 3: 번호가 홀수인 모든 전구의 상태를 전환합니다(즉, 1, 3, ...).
	* 버튼 4: 번호가 j = 3k + 1(k = 0, 1, 2, ...)인 모든 전구의 상태를 전환합니다(즉, 1, 4, 7, 10, ...).

버튼을 모두 합쳐 정확히 presses번 눌러야 합니다. 한 번 누를 때마다 네 버튼 중 아무 버튼이나 선택할 수 있습니다.
두 정수 n과 presses가 주어질 때, 버튼을 presses번 모두 누른 후 나올 수 있는 서로 다른 상태의 개수를 반환하세요.

󰛨 예제 1:
	│ 입력: n = 1, presses = 1
	│ 출력: 2
	│ 설명: 가능한 상태는 다음과 같습니다:
	│ - 버튼 1을 누르면 [off]
	│ - 버튼 2를 누르면 [on]

󰛨 예제 2:
	│ 입력: n = 2, presses = 1
	│ 출력: 3
	│ 설명: 가능한 상태는 다음과 같습니다:
	│ - 버튼 1을 누르면 [off, off]
	│ - 버튼 2를 누르면 [on, off]
	│ - 버튼 3을 누르면 [off, on]

󰛨 예제 3:
	│ 입력: n = 3, presses = 1
	│ 출력: 4
	│ 설명: 가능한 상태는 다음과 같습니다:
	│ - 버튼 1을 누르면 [off, off, off]
	│ - 버튼 2를 누르면 [on, off, on]
	│ - 버튼 3을 누르면 [off, on, off]
	│ - 버튼 4를 누르면 [off, on, on]

 제약 조건:
	* 1 <= n <= 1000
	* 0 <= presses <= 1000

*/
// @leet start
class Solution {
public:
    int flipLights(int n, int presses) {

        // 전구 1은 1,3,4 스위치가 건드림 (1,4,7...)
        // 전구 2는 1,2 스위치가 건드림 (2,4,6,8)
        // 전구 3은 1,3 스위치가 건드림 (1,3,5,7...)
        // 전구 4는 1,2,4 스위치가 건드림
        // 전구 5는 1,3 스위치가 건드림
        // 전구 6은 1,2 스위치가 건드림
        // ----------------------------------------------
        // 전구 7은 1,3,4 스위치가 건드림
        // 전구 8은 1,2 스위치가 건드림
        // 전구 9은 1,3 스위치가 건드림
        // 전구 10은 1,2,4 스위치가 건드림
        // 전구 11은 1,3 스위치가 건드림
        // 전구 12은 1,2 스위치가 건드림

        // 따라서 6개만 보면 된다.

        // o o o o o o 

        // f f f f f f (1)
        // o f o f o f (2)
        // f o f o f o (3)
        // f o o f o o (4)

        // o o o o o o (1,1) (2,2) (3,3) (4,4)
        // f o f f o f (1,2)
        // o f o f o f (1,3)
        // o f f o f f (1,4)
        // f f f f f f (2,3)
        // f f o f f o (2,4)
        // o o f o o f (3,4)
        // f f f f f f (만 불가능하다.)
        
        // f f f f f f (1,1,1) (2,2,2) (3,3,3) (4,4,4)
        // o o o o o o (1,2,3)
        // 나머지는 기존 2 조합들에서 하나를 더 추가하면 모두 조합이 가능하다.

        if (presses == 0) return 1;
        if (n == 1) return 2;
        if (n == 2) {
            if (presses == 1) return 3;
            return 4;
        }

        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8;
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
    EXPECT_EQ(this->s.flipLights(1, 1), 2);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.flipLights(2, 1), 3);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.flipLights(3, 1), 4);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
