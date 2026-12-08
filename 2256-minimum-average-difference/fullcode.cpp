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
https://leetcode.com/problems/minimum-average-difference/
Medium | 2256. Minimum Average Difference

You are given a 0-indexed integer array nums of length n.
The average difference of the index i is the absolute difference between the average of the first i + 1 elements of nums and the average of the last n - i - 1 elements. Both averages should be rounded down to the nearest integer.
Return the index with the minimum average difference. If there are multiple such indices, return the smallest one.
Note:
	* The absolute difference of two numbers is the absolute value of their difference.
	* The average of n elements is the sum of the n elements divided (integer division) by n.
	* The average of 0 elements is considered to be 0.

󰛨 Example 1:
	│ Input: nums = [2,5,3,9,5,3]
	│ Output: 3
	│ Explanation:
	│ - The average difference of index 0 is: |2 / 1 - (5 + 3 + 9 + 5 + 3) / 5| = |2 / 1 - 25 / 5| = |2 - 5| = 3.
	│ - The average difference of index 1 is: |(2 + 5) / 2 - (3 + 9 + 5 + 3) / 4| = |7 / 2 - 20 / 4| = |3 - 5| = 2.
	│ - The average difference of index 2 is: |(2 + 5 + 3) / 3 - (9 + 5 + 3) / 3| = |10 / 3 - 17 / 3| = |3 - 5| = 2.
	│ - The average difference of index 3 is: |(2 + 5 + 3 + 9) / 4 - (5 + 3) / 2| = |19 / 4 - 8 / 2| = |4 - 4| = 0.
	│ - The average difference of index 4 is: |(2 + 5 + 3 + 9 + 5) / 5 - 3 / 1| = |24 / 5 - 3 / 1| = |4 - 3| = 1.
	│ - The average difference of index 5 is: |(2 + 5 + 3 + 9 + 5 + 3) / 6 - 0| = |27 / 6 - 0| = |4 - 0| = 4.
	│ The average difference of index 3 is the minimum average difference so return 3.

󰛨 Example 2:
	│ Input: nums = [0]
	│ Output: 0
	│ Explanation:
	│ The only index is 0 so return 0.
	│ The average difference of index 0 is: |0 / 1 - 0| = |0 - 0| = 0.

 Constraints:
	* 1 <= nums.length <= 10^5
	* 0 <= nums[i] <= 10^5


길이가 n인 0-인덱스 기반 정수 배열 nums가 주어집니다.
인덱스 i의 평균 차이는 nums의 처음 i + 1개 원소의 평균과 마지막 n - i - 1개 원소의 평균 사이의 절대 차이입니다. 두 평균은 모두 가장 가까운 정수로 내림해야 합니다.
평균 차이가 최소인 인덱스를 반환하십시오. 그러한 인덱스가 여러 개 있다면 가장 작은 인덱스를 반환합니다.
참고:
	* 두 수의 절대 차이는 두 수의 차의 절댓값입니다.
	* n개 원소의 평균은 n개 원소의 합을 n으로 나눈(정수 나눗셈) 값입니다.
	* 0개 원소의 평균은 0으로 간주합니다.

󰛨 예제 1:
	│ 입력: nums = [2,5,3,9,5,3]
	│ 출력: 3
	│ 설명:
	│ - 인덱스 0의 평균 차이는 다음과 같습니다: |2 / 1 - (5 + 3 + 9 + 5 + 3) / 5| = |2 / 1 - 25 / 5| = |2 - 5| = 3.
	│ - 인덱스 1의 평균 차이는 다음과 같습니다: |(2 + 5) / 2 - (3 + 9 + 5 + 3) / 4| = |7 / 2 - 20 / 4| = |3 - 5| = 2.
	│ - 인덱스 2의 평균 차이는 다음과 같습니다: |(2 + 5 + 3) / 3 - (9 + 5 + 3) / 3| = |10 / 3 - 17 / 3| = |3 - 5| = 2.
	│ - 인덱스 3의 평균 차이는 다음과 같습니다: |(2 + 5 + 3 + 9) / 4 - (5 + 3) / 2| = |19 / 4 - 8 / 2| = |4 - 4| = 0.
	│ - 인덱스 4의 평균 차이는 다음과 같습니다: |(2 + 5 + 3 + 9 + 5) / 5 - 3 / 1| = |24 / 5 - 3 / 1| = |4 - 3| = 1.
	│ - 인덱스 5의 평균 차이는 다음과 같습니다: |(2 + 5 + 3 + 9 + 5 + 3) / 6 - 0| = |27 / 6 - 0| = |4 - 0| = 4.
	│ 인덱스 3의 평균 차이가 최소 평균 차이이므로 3을 반환합니다.

󰛨 예제 2:
	│ 입력: nums = [0]
	│ 출력: 0
	│ 설명:
	│ 인덱스는 0 하나뿐이므로 0을 반환합니다.
	│ 인덱스 0의 평균 차이는 다음과 같습니다: |0 / 1 - 0| = |0 - 0| = 0.

 제약 조건:
	* 1 <= nums.length <= 10^5
	* 0 <= nums[i] <= 10^5


*/

// @leet start
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        int n = nums.size() - 1;
        long long total_sum = 0;

        int min_index = 0;
        int min_val = 0;

        for (int i = 0; i < nums.size(); i++) {
            total_sum += nums[i];
        }

        // prefix sum 접근 방법

        long long left_sum = 0;
        for (int i = 0; i < nums.size(); i++) {
            left_sum += nums[i];
            long long right_sum = total_sum - left_sum;

            int left_avg = left_sum / (i + 1);
            int right_avg = (i == n) ? 0 : right_sum / (n - i);

            int diff = abs(left_avg - right_avg);

            if (i == 0 || diff < min_val) {
                min_val = diff;
                min_index = i;
            }
        }
        
        return min_index;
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
    vector<int> nums = {2,5,3,9,5,3};
    EXPECT_EQ(this->s.minimumAverageDifference(nums), 3);
}

TEST_F(CLASS_NAME, __LINE__)
{
    vector<int> nums = {0};
    EXPECT_EQ(this->s.minimumAverageDifference(nums), 0);
}


int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
