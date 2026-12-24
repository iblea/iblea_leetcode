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
https://leetcode.com/problems/bulb-switcher/
Medium | 319. Bulb Switcher

There are n bulbs that are initially off. You first turn on all the bulbs, then you turn off every second bulb.
On the third round, you toggle every third bulb (turning on if it's off or turning off if it's on). For the i^th round, you toggle every i bulb. For the n^th round, you only toggle the last bulb.
Return the number of bulbs that are on after n rounds.

󰛨 Example 1:
[img](https://assets.leetcode.com/uploads/2020/11/05/bulb.jpg)
	│ Input: n = 3
	│ Output: 1
	│ Explanation: At first, the three bulbs are [off, off, off].
	│ After the first round, the three bulbs are [on, on, on].
	│ After the second round, the three bulbs are [on, off, on].
	│ After the third round, the three bulbs are [on, off, off]. 
	│ So you should return 1 because there is only one bulb is on.

󰛨 Example 2:
	│ Input: n = 0
	│ Output: 0

󰛨 Example 3:
	│ Input: n = 1
	│ Output: 1

 Constraints:
	* 0 <= n <= 10^9


처음에 모두 꺼져 있는 전구 n개가 있습니다. 먼저 모든 전구를 켠 다음, 2의 배수 번째 전구를 모두 끕니다.
세 번째 라운드에서는 3의 배수 번째 전구의 상태를 모두 전환합니다(꺼져 있으면 켜고, 켜져 있으면 끕니다). i번째 라운드에서는 i의 배수 번째 전구의 상태를 모두 전환합니다. n번째 라운드에서는 마지막 전구의 상태만 전환합니다.
n번의 라운드가 끝난 후 켜져 있는 전구의 개수를 반환하세요.

󰛨 예제 1:
[img](https://assets.leetcode.com/uploads/2020/11/05/bulb.jpg)
	│ 입력: n = 3
	│ 출력: 1
	│ 설명: 처음에 전구 세 개의 상태는 [off, off, off]입니다.
	│ 첫 번째 라운드 후, 전구 세 개의 상태는 [on, on, on]입니다.
	│ 두 번째 라운드 후, 전구 세 개의 상태는 [on, off, on]입니다.
	│ 세 번째 라운드 후, 전구 세 개의 상태는 [on, off, off]입니다.
	│ 켜져 있는 전구가 하나뿐이므로 1을 반환해야 합니다.

󰛨 예제 2:
	│ 입력: n = 0
	│ 출력: 0

󰛨 예제 3:
	│ 입력: n = 1
	│ 출력: 1

 제약 조건:
	* 0 <= n <= 10^9

*/
// @leet start
class Solution {
public:
    int bulbSwitch(int n) {
        // o o o o o o (1)
        // o f o f o f (2)
        // o f f f o o (3)
        // o f f o o o (4)
        // o f f o f o (5)
        // o f f o f f (6)
        return (int)sqrt(n);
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
    EXPECT_EQ(this->s.bulbSwitch(3), 1);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.bulbSwitch(0), 0);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.bulbSwitch(1), 1);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
