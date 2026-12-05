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