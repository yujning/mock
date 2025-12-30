#include <catch.hpp>
#include <kitty/kitty.hpp>
#include <iostream>

TEST_CASE( "8-variable permutation example", "[kitty3]" )
{
    // 1. 创建并打印初始真值表（8变量，256位）
    kitty::dynamic_truth_table tt(8);
    
    // 创建一个简单的示例函数：f(x1,x2,...,x8) = x1 AND x2
    // 或者用其他方式初始化，这里用随机生成
    kitty::create_random(tt);
    
    std::cout << "初始真值表 (8变量):\n";
    kitty::print_binary(tt, std::cout);
    std::cout << "\n十六进制: " << kitty::to_hex(tt) << "\n\n";
    
    // 2. 定义变量置换（8变量 12345678 → 34567812）
    // 原变量索引：x1=0, x2=1, x3=2, x4=3, x5=4, x6=5, x7=6, x8=7
    // 新顺序：3 4 5 6 7 8 1 2 → 索引：{2, 3, 4, 5, 6, 7, 0, 1}
    std::vector<uint32_t> var_perm = {2, 3, 4, 5, 6, 7, 0, 1};
    
    // 3. 计算对应的位级置换（256位）
    std::vector<uint32_t> bit_perm(256); // 2^8 = 256
    for (uint32_t i = 0; i < 256; ++i) {
        uint32_t new_idx = 0;
        // 对每个原变量位
        for (uint32_t v = 0; v < 8; ++v) {
            if (i & (1 << v)) {  // 原变量v为1
                new_idx |= (1 << var_perm[v]);  // 设置到新位置
            }
        }
        bit_perm[new_idx] = i;
    }
    
    // 4. 应用置换
    auto masks = kitty::compute_permutation_masks(tt, bit_perm);
    auto new_tt = kitty::permute_with_masks(tt, masks);
    
    // 5. 打印重排后的真值表
    std::cout << "重排后真值表 (变量顺序 34567812):\n";
    kitty::print_binary(new_tt, std::cout);
    std::cout << "\n十六进制: " << kitty::to_hex(new_tt) << "\n";
    

}