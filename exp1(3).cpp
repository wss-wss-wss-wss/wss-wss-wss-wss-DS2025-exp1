#include <iostream>
#include <vector>
#include <stack>
#include <cstdlib>
#include <ctime>
using namespace std;

int largestRectangleArea(vector<int>& heights) {
    stack<int> st;
    int maxArea = 0;
    heights.push_back(0); // 哨兵处理边界
    for (int i = 0; i < heights.size(); ++i) {
        while (!st.empty() && heights[i] < heights[st.top()]) {
            int height = heights[st.top()];
            st.pop();
            int width = st.empty() ? i : i - st.top() - 1;
            maxArea = max(maxArea, height * width);
        }
        st.push(i);
    }
    return maxArea;
}

int main() {
    int n;
    cout << "===== 用户输入测试 =====" << endl;
    cout << "请输入柱子数量（1-105）：";
    cin >> n;
    if (n < 1 || n > 105) {
        cout << "柱子数量无效！" << endl;
        return 1;
    }
    vector<int> userHeights;
    cout << "请依次输入每个柱子的高度（0-104）：" << endl;
    for (int i = 0; i < n; ++i) {
        int h;
        cin >> h;
        if (h < 0 || h > 104) {
            cout << "高度无效！" << endl;
            return 1;
        }
        userHeights.push_back(h);
    }
    int userArea = largestRectangleArea(userHeights);
    cout << "用户输入数据的最大矩形面积：" << userArea << endl;
    
    cout << "\n===== 随机测试（共10组） =====" << endl;
    srand(time(0));
    for (int i = 0; i < 10; ++i) {
        int len = rand() % 105 + 1; // 生成1-105的长度
        vector<int> randHeights;
        cout << "第" << i+1 << "组随机输入：";
        for (int j = 0; j < len; ++j) {
            int h = rand() % 105; // 生成0-104的高度
            randHeights.push_back(h);
            cout << h << " ";
        }
        cout << endl;
        int randArea = largestRectangleArea(randHeights);
        cout << "第" << i+1 << "组最大面积：" << randArea << endl;
    }

    return 0;
}
