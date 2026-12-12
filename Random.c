#include <stdint.h>
#include <stdlib.h>

// 定义 Xorshift128+ 的状态结构，或者直接使用静态变量
// 这里使用静态变量来保持函数调用的状态
static uint64_t s_state0 = 0;
static uint64_t s_state1 = 0;
static int s_initialized = 0;
static int s_last_seed = 0; // 用于检测种子是否变化

/**
 * Xorshift128+ 核心步进函数
 * 更新内部状态并返回一个 64 位伪随机整数
 */
static uint64_t xorshift128plus_next() {
    uint64_t s1 = s_state0;
    const uint64_t s0 = s_state1;
    
    s_state0 = s0;
    s1 ^= s1 << 23; // a
    s_state1 = s1 ^ s0 ^ (s1 >> 17) ^ (s0 >> 26); // b, c
    
    return s_state1 + s0;
}

/**
 * 使用给定的 seed 初始化 Xorshift128+ 的状态
 * 简单的初始化策略：将 seed 扩展为两个 64 位状态
 */
static void xorshift128plus_init(int seed) {
    // 使用 splitmix64 或简单哈希将单个 32/64 位种子扩展为两个高质量 64 位状态
    // 这里使用一种常见的简单初始化方法，避免状态全0或相关性过高
    uint64_t z = (uint64_t)seed;
    
    // 简单的混合函数，确保初始状态分布均匀
    s_state0 = z ^ 0x9E3779B97F4A7C15ULL; // 黄金比例常数
    s_state1 = (z ^ 0xBF58476D1CE4E5B9ULL) | 1ULL; // 确保不为0
    
    // 为了更好的随机性，通常建议预跑几次以消除初始种子的线性特征
    for (int i = 0; i < 10; ++i) {
        xorshift128plus_next();
    }
}

/**
 * 生成 [_a, _b] 之间的随机浮点数
 * 
 * @param _a 区间下界
 * @param _b 区间上界
 * @param seed 随机数种子。如果与上次调用的 seed 相同，则继续之前的随机序列；
 *             如果不同，则重置随机数生成器状态。
 * @return 范围内的随机浮点数
 */
float random_float(float _a, float _b, int seed) {
    // 1. 检查种子是否变化，决定是否重置状态
    if (!s_initialized || seed != s_last_seed) {
        xorshift128plus_init(seed);
        s_last_seed = seed;
        s_initialized = 1;
    }

    // 2. 生成下一个 64 位随机整数
    uint64_t rand_int = xorshift128plus_next();

    // 3. 将 64 位整数转换为 [0.0, 1.0) 之间的 double
    // 2^64 = 18446744073709551616.0
    // 使用 53 位精度（double 的尾数精度）以确保均匀分布
    // 取高 53 位
    double ratio = (double)(rand_int >> 11) / (double)(1ULL << 53);

    // 4. 线性映射到 [_a, _b]
    // 结果范围: [_a, _b) 
    // 如果需要严格包含 _b，可以考虑极小概率的边缘处理，但通常浮点精度下 [_a, _b) 已足够
    float result = (float)(_a + ratio * (_b - _a));

    return result;
}