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
https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
Medium | 2086. Minimum Number of Food Buckets to Feed the Hamsters

You are given a 0-indexed string hamsters where hamsters[i] is either:
	* 'H' indicating that there is a hamster at index i, or
	* '.' indicating that index i is empty.
You will add some number of food buckets at the empty indices in order to feed the hamsters. A hamster can be fed if there is at least one food bucket to its left or to its right. More formally, a hamster at index i can be fed if you place a food bucket at index i - 1 and/or at index i + 1.
Return the minimum number of food buckets you should place at empty indices to feed all the hamsters or -1 if it is impossible to feed all of them.

󰛨 Example 1:
[img](https://assets.leetcode.com/uploads/2022/11/01/example1.png)
	│ Input: hamsters = "H..H"
	│ Output: 2
	│ Explanation: We place two food buckets at indices 1 and 2.
	│ It can be shown that if we place only one food bucket, one of the hamsters will not be fed.

󰛨 Example 2:
[img](https://assets.leetcode.com/uploads/2022/11/01/example2.png)
	│ Input: hamsters = ".H.H."
	│ Output: 1
	│ Explanation: We place one food bucket at index 2.

󰛨 Example 3:
[img](https://assets.leetcode.com/uploads/2022/11/01/example3.png)
	│ Input: hamsters = ".HHH."
	│ Output: -1
	│ Explanation: If we place a food bucket at every empty index as shown, the hamster at index 2 will not be able to eat.

 Constraints:
	* 1 <= hamsters.length <= 10^5
	* hamsters[i] is either'H' or '.'.


인덱스가 0부터 시작하는 문자열 hamsters가 주어지며, hamsters[i]는 다음 중 하나입니다:
	* 'H': 인덱스 i에 햄스터가 있음을 나타냅니다.
	* '.': 인덱스 i가 비어 있음을 나타냅니다.
햄스터에게 먹이를 주기 위해 비어 있는 인덱스에 먹이통을 몇 개 놓으려고 합니다. 햄스터는 왼쪽이나 오른쪽에 먹이통이 하나 이상 있으면 먹이를 먹을 수 있습니다. 더 정확히 말하면, 인덱스 i에 있는 햄스터는 인덱스 i - 1 또는 인덱스 i + 1(또는 둘 다)에 먹이통을 놓으면 먹이를 먹을 수 있습니다.
모든 햄스터에게 먹이를 주기 위해 비어 있는 인덱스에 놓아야 하는 먹이통의 최소 개수를 반환하세요. 모든 햄스터에게 먹이를 주는 것이 불가능하다면 -1을 반환하세요.

󰛨 예제 1:
[img](https://assets.leetcode.com/uploads/2022/11/01/example1.png)
	│ 입력: hamsters = "H..H"
	│ 출력: 2
	│ 설명: 인덱스 1과 2에 먹이통 두 개를 놓습니다.
	│ 먹이통을 하나만 놓으면 햄스터 중 한 마리는 먹이를 먹지 못한다는 것을 보일 수 있습니다.

󰛨 예제 2:
[img](https://assets.leetcode.com/uploads/2022/11/01/example2.png)
	│ 입력: hamsters = ".H.H."
	│ 출력: 1
	│ 설명: 인덱스 2에 먹이통 하나를 놓습니다.

󰛨 예제 3:
[img](https://assets.leetcode.com/uploads/2022/11/01/example3.png)
	│ 입력: hamsters = ".HHH."
	│ 출력: -1
	│ 설명: 그림처럼 비어 있는 모든 인덱스에 먹이통을 놓더라도, 인덱스 2에 있는 햄스터는 먹이를 먹을 수 없습니다.

 제약 조건:
	* 1 <= hamsters.length <= 10^5
	* hamsters[i]는 'H' 또는 '.'입니다.

*/

// @leet start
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
    EXPECT_EQ(this->s.minimumBuckets("H..H"), 2);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets(".H.H."), 1);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets(".HHH."), -1);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets("H.H.H"), 2);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets("H.H.H.H"), 2);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets(".H.H.H.H"), 2);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets(".HH..H"), 3);
}

TEST_F(CLASS_NAME, __LINE__)
{
    EXPECT_EQ(this->s.minimumBuckets(".HH..HH..H"), 5);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
