#include<bits/stdc++.h>
#define u32 unsigned int
using namespace std;

class Solution
{
public:
    // 银行家算法：判断是否存在安全序列，存在则输出
    // 参数说明：
    //   NEED: 进程的需求矩阵（输出参数，会被填充）
    //   resource_num: 资源种类数（原a）
    //   process_num: 进程数（原b）
    //   MAX: 进程最大需求矩阵
    //   ALLOCATION: 进程已分配资源矩阵
    //   available: 系统初始可用资源
    bool solve1(
        vector<vector<u32>> &NEED,
        u32 resource_num,
        u32 process_num,
        const vector<vector<u32>> &MAX,
        const vector<vector<u32>> &ALLOCATION,
        vector<u32> available
    ) 
    {
        // 1. 计算NEED矩阵：NEED[i][j] = MAX[i][j] - ALLOCATION[i][j]
        NEED.clear();
        for (u32 i = 0; i < process_num; i++) {
            vector<u32> temp_need(resource_num);
            for (u32 j = 0; j < resource_num; j++) {
                temp_need[j] = MAX[i][j] - ALLOCATION[i][j];
            }
            NEED.push_back(temp_need);
        }

        vector<bool> finished(process_num, false); // 标记进程是否完成
        vector<u32> safe_sequence;                 // 安全序列
        u32 finished_count = 0;                    // 已完成进程数

        // 循环查找可执行进程，直到所有进程完成或无可用进程
        while (finished_count < process_num) {
            bool find = false; // 标记本轮是否找到可执行进程

            // 遍历所有未完成进程
            for (u32 i = 0; i < process_num; i++) {
                if (finished[i]) continue;

                // 检查该进程的所有资源需求是否≤当前可用资源
                bool can_execute = true;
                for (u32 j = 0; j < resource_num; j++) {
                    if (NEED[i][j] > available[j]) {
                        can_execute = false;
                        break;
                    }
                }

                // 若可执行，释放该进程的资源（更新可用资源）
                if (can_execute) {
                    // 可用资源 = 原可用资源 + 该进程已分配资源
                    for (u32 j = 0; j < resource_num; j++) {
                        available[j] += ALLOCATION[i][j];
                    }
                    finished[i] = true;
                    safe_sequence.push_back(i);
                    finished_count++;
                    find = true;
                }
            }

            // 本轮未找到可执行进程，说明无安全序列
            if (!find) {
                cout << "无安全序列" << endl;
                return false;
            }
        }

        // 输出安全序列
        cout << "安全序列：";
        for (u32 i = 0; i < safe_sequence.size(); i++) {
            cout << safe_sequence[i] << (i == safe_sequence.size()-1 ? "\n" : " ");
        }
        return true;
    }

    // 输入一维向量（如初始可用资源）
    void cin_vec(vector<u32> &vec, u32 size) {
        vec.resize(size);
        for (u32 i = 0; i < size; i++) {
            cin >> vec[i];
        }
    }

    // 输入二维矩阵（如MAX/ALLOCATION）
    void cin_matrix(vector<vector<u32>> &mat, u32 row, u32 col) {
        mat.resize(row, vector<u32>(col));
        for (u32 i = 0; i < row; i++) {
            for (u32 j = 0; j < col; j++) {
                cin >> mat[i][j];
            }
        }
    }
};

int main()
{
    Solution orj;
    u32 resource_num, process_num;

    // 1. 输入资源种类数 + 初始可用资源
    cout << "请输入资源种类数：";
    cin >> resource_num;
    vector<u32> available;
    cout << "请输入初始可用资源（空格分隔）：";
    orj.cin_vec(available, resource_num);

    // 2. 输入进程数 + MAX矩阵（各进程最大需求）
    cout << "请输入进程数：";
    cin >> process_num;
    vector<vector<u32>> MAX;
    cout << "请输入MAX矩阵（每行对应一个进程的最大资源需求，空格分隔）：" << endl;
    orj.cin_matrix(MAX, process_num, resource_num);

    // 3. 输入ALLOCATION矩阵（各进程已分配资源）
    vector<vector<u32>> ALLOCATION;
    cout << "请输入ALLOCATION矩阵（每行对应一个进程的已分配资源，空格分隔）：" << endl;
    orj.cin_matrix(ALLOCATION, process_num, resource_num); 

    // 4. 执行银行家算法
    vector<vector<u32>> NEED;
    bool is_safe = orj.solve1(NEED, resource_num, process_num, MAX, ALLOCATION, available);

    return 0;
}