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