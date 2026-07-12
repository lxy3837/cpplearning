#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <complex>

using namespace std;

// 定义圆周率π，用acos(-1.0)可以得到非常精确的值
const double PI = acos(-1.0);
// 用 Complex 来代表一个复数，方便后续使用
using Complex = complex<double>;

/*
 * @brief 迭代实现的快速傅里叶变换 (FFT)
 * @param a 复数向量，输入信号，同时也会存储变换后的结果
 * @param invert 如果为 true，则执行逆 FFT (IFFT)
 */
void fft(vector<Complex>& a, bool invert) {
    // n 是我们要处理的信号的长度。
    // 这个长度在整个FFT过程中都是核心，所有的分块和计算都是基于这个长度的。
    int n = a.size();

    // --- 第一步：位反转置换 (Bit-reversal permutation) ---
    // 为什么要做位反转？
    // 因为我们用的是一种“自底向上”的迭代算法。想象一下，我们把一个8点的信号
    // 不断地对半分割，直到每个子信号只有1个点。最后合并的时候，需要把正确的
    // “小信号”组合在一起。位反转就是为了提前把这些“小信号”在数组中排好队，
    // 方便后续的合并操作。
    // 例如，对于n=8 (二进制 1000)，索引 i 的二进制是 b2 b1 b0，
    // 位反转后的索引 j 就是 b0 b1 b2。
    // i: 0(000) -> j: 0(000)
    // i: 1(001) -> j: 4(100)
    // i: 2(010) -> j: 2(010)
    // i: 3(011) -> j: 6(110)
    // ... 以此类推
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1; // bit 初始为 n/2
        // 这段循环是在计算 j 的下一位
        for (; (j & bit); bit >>= 1) {
            j ^= bit; // 如果 j 的当前位已经是1，就把它置0
        }
        j ^= bit; // 把 j 的当前位设为1
        
        // 如果 i < j，就交换 a[i] 和 a[j]
        // 这样可以确保每个 pair 只交换一次
        if (i < j) {
            swap(a[i], a[j]);
        }
    }

    // --- 第二步：Cooley-Tukey FFT 算法主体（蝶形运算）---
    // 我们从长度为2的子信号开始合并，一直合并到长度为n的完整信号
    // len 代表当前正在合并的子信号的长度
    for (int len = 2; len <= n; len <<= 1) { // len <<= 1 等价于 len = len * 2
        
        // 计算“旋转因子”的角度。旋转因子是复数，它负责在频域中“旋转”信号。
        // 角度 = 2 * PI / len。如果是逆FFT，角度要取反。
        double ang = 2 * PI / len * (invert ? -1 : 1);
        Complex wlen(cos(ang), sin(ang)); // 生成主旋转因子
        
        // 遍历整个数组，每次处理一个长度为 len 的块
        for (int i = 0; i < n; i += len) {
            Complex w(1); // 每个块内部的旋转因子，从1开始
            
            // 处理块内的前半部分和后半部分
            for (int j = 0; j < len / 2; ++j) {
                // u 是块内前半部分的一个点
                Complex u = a[i + j];
                // v 是块内后半部分对应的点，乘以当前的旋转因子 w
                Complex v = a[i + j + len / 2] * w;
                
                // 蝶形运算的核心公式
                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;
                
                // 更新旋转因子，准备处理下一个点
                w *= wlen;
            }
        }
    }

    // --- 第三步：逆FFT的特殊处理 ---
    // 如果是执行逆FFT，根据公式，最后需要将所有结果都除以 n，才能得到正确的时域信号。
    if (invert) {
        for (auto& x : a) {
            x /= n;
        }
    }
}

/*
 * @brief 计算两个多项式的乘积（基于 FFT）
 * @param a 第一个多项式的系数向量 (从低次幂到高次幂)
 * @param b 第二个多项式的系数向量 (从低次幂到高次幂)
 * @return 乘积多项式的系数向量
 */
vector<long long> multiply(const vector<int>& a, const vector<int>& b) {
    // 1. 准备工作：将整数系数转换为复数，并调整长度
    // FFT 处理的是复数，所以我们先把输入的整数系数向量转换成复数向量。
    vector<Complex> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    
    // 计算结果多项式的最高次幂是 (a.size()-1) + (b.size()-1)
    // 所以结果向量的长度至少需要 a.size() + b.size() - 1
    // 为了满足 FFT 的要求（长度必须是2的幂），我们找到一个最小的 n，
    // 使得 n 是2的幂，并且 n >= a.size() + b.size() - 1
    int n = 1;
    while (n < (int)a.size() + (int)b.size() - 1) {
        n <<= 1; // n = n * 2
    }
    
    // 将两个复数向量的长度都扩展到 n，多余的部分会自动用 0 填充。
    // 这些填充的0不会影响最终结果，只是为了满足算法的长度要求。
    fa.resize(n);
    fb.resize(n);

    // 2. 执行 FFT
    // 把时域的系数向量转换到频域
    fft(fa, false);
    fft(fb, false);

    // 3. 频域相乘
    // 根据卷积定理，时域的卷积（对应多项式乘法）等于频域的逐点相乘。
    // 所以我们把两个频域向量的对应元素相乘。
    for (int i = 0; i < n; ++i) {
        fa[i] *= fb[i];
    }

    // 4. 执行逆 FFT
    // 将相乘后的频域向量转换回时域，得到最终结果的复数形式。
    fft(fa, true);

    // 5. 处理结果
    // 由于输入的系数都是整数，逆FFT的结果的实部应该非常接近整数。
    // 我们取每个复数的实部，并四舍五入到最近的整数。
    vector<long long> result(n);
    for (int i = 0; i < n; ++i) {
        result[i] = round(fa[i].real());
    }

    // 移除结果向量末尾多余的零，让它看起来更干净。
    // 例如，如果结果是 [4, 13, 22, 15, 0, 0]，我们会把它变成 [4, 13, 22, 15]
    while (!result.empty() && result.back() == 0) {
        result.pop_back();
    }

    return result;
}

// 示例用法
int main() {
    // 多项式 1: 1 + 2x + 3x^2
    // 系数向量是 [1, 2, 3]，分别对应 x^0, x^1, x^2 的系数
    vector<int> a = {1, 2};
    
    // 多项式 2: 4 + 5x
    // 系数向量是 [4, 5]，分别对应 x^0, x^1 的系数
    vector<int> b = {1, 2, 1};

    // 调用 multiply 函数计算它们的乘积
    vector<long long> res = multiply(a, b);

    // 输出结果: 4 + 13x + 22x^2 + 15x^3
    // 对应的系数向量是 [4, 13, 22, 15]
    cout << "Result polynomial coefficients: ";
    for (long long x : res) {
        cout << x << " ";
    }
    cout << endl;

    return 0;
}