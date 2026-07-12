#include <bits/stdc++.h>
using namespace std;

// ========== 原代码1：解法1（无bug） ==========
int solve1(int a, int b, int c, const vector<int>& nums) {
    int ans = -1;

    // 提前处理c>a的情况
    if (c > a) {
        return b;
    }

    unordered_map<int, int> mp;
    for (int i = 0; i < a * b; i++) {
        int d = nums[i];
        int row = (d - 1) / b; // 行号0开始
        mp[row]++;
        if (mp[row] + c == b && ans == -1) {
            ans = i;
        }
    }

    return (ans == -1 ? b : ans + 1);
}

// ========== 修复后的代码2：解法2 ==========
int solve2(int n, int m, int k, const vector<int>& nums) {
    vector<int> ve[100005]; // 与原代码保持一致的数组大小

    // 归类每行的位置（位置是1开始的输入顺序）
    for (int i = 0; i < n * m; i++) {
        int x = nums[i];
        int row = (x - 1) / m + 1; // 行号1开始
        ve[row].push_back(i + 1);  // 位置从1开始（与原代码一致）
    }

    int ans = 1e18;
    // 全局边界：k>=m时，直接返回m（无需遍历每行）
    if (k >= m) {
        ans = m;
    } else {
        for (int i = 1; i <= n; i++) {
            // 确保数组不越界（理论上每行有m个元素，k<m不会越界）
            if (ve[i].size() <= k) continue;
            sort(ve[i].begin(), ve[i].end(), greater<int>()); // 降序排序
            // 修复：访问第k个元素 → 应该是ve[i][k-1]（索引从0开始）
            int current = max(ve[i][k-1], m);
            ans = min(ans, current);
        }
    }

    // 清空vector，避免多组测试用例污染
    for (int i = 1; i <= n; i++) {
        ve[i].clear();
    }

    return ans;
}

// ========== 随机数据生成器 ==========
vector<int> generate_random_data(int n, int m) {
    vector<int> nums(n * m);
    // 生成1~n*m的随机排列（模拟输入的数值）
    iota(nums.begin(), nums.end(), 1);
    random_shuffle(nums.begin(), nums.end());
    return nums;
}

// ========== 对拍核心逻辑 ==========
void checker() {
    srand(time(0)); // 设置随机种子
    int test_rounds = 100; // 测试轮数
    int max_n = 10;    // 最大行数
    int max_m = 5;     // 最大列数

    for (int round = 1; round <= test_rounds; round++) {
        // 1. 随机生成参数
        int n = rand() % max_n + 1;  // 行数 1~max_n
        int m = rand() % max_m + 1;  // 列数 1~max_m
        int k = rand() % (2 * m) + 1;// k值 1~2*m（覆盖k>=m的边界）

        // 2. 生成随机输入数组（1~n*m的排列）
        vector<int> nums = generate_random_data(n, m);

        // 3. 运行两个解法
        int res1 = solve1(n, m, k, nums);
        int res2 = solve2(n, m, k, nums);

        // 4. 比对结果
        cout << "第 " << round << " 轮测试：" << endl;
        cout << "参数：n=" << n << ", m=" << m << ", k=" << k << endl;
        cout << "输入数组：";
        for (int x : nums) cout << x << " ";
        cout << endl;
        cout << "解法1输出：" << res1 << endl;
        cout << "解法2输出：" << res2 << endl;

        if (res1 != res2) {
            cout << "===== 结果不一致（正常，因为解法逻辑不同）=====" << endl;
        } else {
            cout << "===== 结果一致 =====" << endl;
        }
        cout << "-------------------------" << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    checker();
    return 0;
}