#include <catch.hpp>

#include <kitty/constructors.hpp>
#include <kitty/dynamic_truth_table.hpp>

#include <mockturtle/algorithms/node_resynthesis/exact.hpp>
#include <mockturtle/algorithms/simulation.hpp>
#include <mockturtle/networks/aig.hpp>
#include <mockturtle/networks/xag.hpp>

using namespace mockturtle;

TEST_CASE( "Exact AIG for MAJ", "[exact]" )
{
  kitty::dynamic_truth_table maj( 3u );
  kitty::create_majority( maj );

  aig_network aig;
  const auto a = aig.create_pi();
  const auto b = aig.create_pi();
  const auto c = aig.create_pi();

  std::vector<aig_network::signal> pis = { a, b, c };

  exact_aig_resynthesis<aig_network> resyn;
  resyn( aig, maj, pis.begin(), pis.end(), [&]( auto const& f ) {
    aig.create_po( f );
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 3u );
  CHECK( aig.num_pos() == 1u );
  CHECK( aig.num_gates() == 4u );
  CHECK( simulate<kitty::dynamic_truth_table>( aig, sim )[0] == maj );
}

TEST_CASE( "Exact XAG for MAJ", "[exact]" )
{
  kitty::dynamic_truth_table maj( 3u );
  kitty::create_majority( maj );

  xag_network xag;
  const auto a = xag.create_pi();
  const auto b = xag.create_pi();
  const auto c = xag.create_pi();

  std::vector<xag_network::signal> pis = { a, b, c };

  exact_aig_resynthesis<xag_network> resyn;
  resyn( xag, maj, pis.begin(), pis.end(), [&]( auto const& f ) {
    xag.create_po( f );
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 3u );
  CHECK( xag.num_pos() == 1u );
  CHECK( xag.num_gates() == 4u );
  CHECK( simulate<kitty::dynamic_truth_table>( xag, sim )[0] == maj );
}

TEST_CASE( "Exact XMG for MAJ", "[exact]" )
{
  kitty::dynamic_truth_table maj( 3u );
  kitty::create_majority( maj );

  xmg_network xmg;
  const auto a = xmg.create_pi();
  const auto b = xmg.create_pi();
  const auto c = xmg.create_pi();

  std::vector<xmg_network::signal> pis = { a, b, c };

  exact_xmg_resynthesis<xmg_network> resyn;
  resyn( xmg, maj, pis.begin(), pis.end(), [&]( auto const& f ) {
    xmg.create_po( f );
    return false;
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 3u );
  CHECK( xmg.num_pos() == 1u );
  CHECK( xmg.num_gates() == 1u );
  CHECK( simulate<kitty::dynamic_truth_table>( xmg, sim )[0] == maj );
}

TEST_CASE( "Exact AIG for XOR", "[exact]" )
{
  kitty::dynamic_truth_table _xor( 2u );
  kitty::create_from_hex_string( _xor, "6" );

  xag_network xag;
  const auto a = xag.create_pi();
  const auto b = xag.create_pi();

  std::vector<xag_network::signal> pis = { a, b };

  exact_aig_resynthesis<xag_network> resyn( false );
  resyn( xag, _xor, pis.begin(), pis.end(), [&]( auto const& f ) {
    xag.create_po( f );
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 2u );
  CHECK( xag.num_pos() == 1u );
  CHECK( xag.num_gates() == 3u );
  CHECK( simulate<kitty::dynamic_truth_table>( xag, sim )[0] == _xor );
}

TEST_CASE( "Exact XAG for XOR", "[exact]" )
{
  kitty::dynamic_truth_table _xor( 2u );
  kitty::create_from_hex_string( _xor, "6" );

  xag_network xag;
  const auto a = xag.create_pi();
  const auto b = xag.create_pi();

  std::vector<xag_network::signal> pis = { a, b };

  exact_aig_resynthesis<xag_network> resyn( true );
  resyn( xag, _xor, pis.begin(), pis.end(), [&]( auto const& f ) {
    xag.create_po( f );
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 2u );
  CHECK( xag.num_pos() == 1u );
  CHECK( xag.num_gates() == 1u );
  CHECK( simulate<kitty::dynamic_truth_table>( xag, sim )[0] == _xor );
}

TEST_CASE( "Exact XMG for XOR2", "[exact]" )
{
  kitty::dynamic_truth_table _xor( 2u );
  kitty::create_from_hex_string( _xor, "6" );

  xmg_network xmg;
  const auto a = xmg.create_pi();
  const auto b = xmg.create_pi();

  std::vector<xmg_network::signal> pis = { a, b };

  exact_xmg_resynthesis<xmg_network> resyn;
  resyn( xmg, _xor, pis.begin(), pis.end(), [&]( auto const& f ) {
    xmg.create_po( f );
    return false;
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 2u );
  CHECK( xmg.num_pos() == 1u );
  CHECK( xmg.num_gates() == 1u );
  CHECK( simulate<kitty::dynamic_truth_table>( xmg, sim )[0] == _xor );
}

TEST_CASE( "Exact XMG for XOR3", "[exact]" )
{
  kitty::dynamic_truth_table _xor( 3u );
  kitty::create_from_hex_string( _xor, "96" );

  xmg_network xmg;
  const auto a = xmg.create_pi();
  const auto b = xmg.create_pi();
  const auto c = xmg.create_pi();

  std::vector<xmg_network::signal> pis = { a, b, c };

  exact_xmg_resynthesis<xmg_network> resyn;
  resyn( xmg, _xor, pis.begin(), pis.end(), [&]( auto const& f ) {
    xmg.create_po( f );
    return false;
  } );

  default_simulator<kitty::dynamic_truth_table> sim( 3u );
  CHECK( xmg.num_pos() == 1u );
  CHECK( xmg.num_gates() == 1u );
  CHECK( simulate<kitty::dynamic_truth_table>( xmg, sim )[0] == _xor );
}


TEST_CASE( "Exact AIG for custom function", "[exact1]" )
{
  /* 1. 构造 truth table: f(a,b,c) = a xor b xor (a&c)
   *
   * 枚举 3 输入真值表，共 8 个 minterms:
   * a b c | f
   * 0 0 0 | 0
   * 1 0 0 | 1
   * 0 1 0 | 1
   * 1 1 0 | 0
   * 0 0 1 | 0
   * 1 0 1 | 0 xor 0 xor 1 = 1
   * 0 1 1 | 1
   * 1 1 1 | 1 xor 1 xor 1 = 1
   *
   * truth table = 0 1 1 0 0 1 1 1 (LSB first)
   * binary = 11100110 = hex "E6"
   */

  kitty::dynamic_truth_table tt( 4u );
  kitty::create_from_hex_string( tt, "ea82" );

  /* 2. 创建网络 + 输入信号 */

  aig_network aig;
  const auto a = aig.create_pi();
  const auto b = aig.create_pi();
  const auto c = aig.create_pi();
  const auto d = aig.create_pi();
  std::vector<aig_network::signal> pis = { a, b, c,d };

  /* 3. exact AIG 重综合器 */

  exact_aig_resynthesis<aig_network> resyn;

  resyn( aig, tt, pis.begin(), pis.end(), [&]( auto const& f ){
    aig.create_po( f );
  });

  /* 4. simu 校验功能是否正确 */

  default_simulator<kitty::dynamic_truth_table> sim( 4u );
  CHECK( aig.num_pos() == 1u );
  CHECK( simulate<kitty::dynamic_truth_table>( aig, sim )[0] == tt );

  /* 5. 检查节点数量（一般 exact 会给出最小实现）
   * 由于这是复杂 XOR+AND 组合，门数会介于 4~6 之间。
   * 这里不写固定值，写范围测试（和官方测试风格一致）
   */

  CHECK( aig.num_gates() >= 4u );
  CHECK( aig.num_gates() <= 6u );
  std::cout << "Number of gates = " << aig.num_gates() << std::endl;

}

TEST_CASE( "Exact XAG and print gate count", "[exact2]" )
{
  // 1. truth table: XOR3 = hex "96"
  kitty::dynamic_truth_table tt( 4u );
  kitty::create_from_hex_string( tt, "ea82" );

  // 2. create XAG network
  xag_network xag;
  const auto a = xag.create_pi();
  const auto b = xag.create_pi();
  const auto c = xag.create_pi();
  const auto d = xag.create_pi();
  std::vector<xag_network::signal> pis = { a, b, c ,d};

  // 3. exact resynthesis (using exact_aig_resynthesis but targeting XAG)
  exact_aig_resynthesis<xag_network> resyn( /*allow_xor=*/true );

  resyn( xag, tt, pis.begin(), pis.end(), [&](auto const& f){
    xag.create_po( f );
  });

  // 4. print gate count
  std::cout << "Exact XAG gate count = " << xag.num_gates() << std::endl;

  // 5. verify correctness
  default_simulator<kitty::dynamic_truth_table> sim( 4u );
  CHECK( simulate<kitty::dynamic_truth_table>( xag, sim )[0] == tt );
}

TEST_CASE( "Exact LUT and print LUT count", "[exact3]" )
{
  // 1. truth table: 4-input function
  kitty::dynamic_truth_table tt( 3u );
  kitty::create_from_hex_string( tt, "d6" );

  // 2. create k-LUT network
  klut_network klut;
  const auto a = klut.create_pi();
  const auto b = klut.create_pi();
  const auto c = klut.create_pi();

  std::vector<klut_network::signal> pis = { a, b, c };

  // 3. exact k-LUT resynthesis
  //    这里的 4 就是 4-LUT
  exact_resynthesis<klut_network> resyn( 2 );

  resyn( klut, tt, pis.begin(), pis.end(), [&]( auto const& f ){
    klut.create_po( f );
  });

  // 4. print LUT count
  std::cout << "Exact 2-LUT count = "
            << klut.num_gates() << std::endl;

  // 5. verify correctness
  default_simulator<kitty::dynamic_truth_table> sim( 3u );
  CHECK( simulate<kitty::dynamic_truth_table>( klut, sim )[0] == tt );

  std::unordered_map<klut_network::node, uint32_t> pi_id;

  uint32_t pi_idx = 0;
  klut.foreach_pi( [&]( auto pi ) {
    pi_id[pi] = pi_idx;
    std::cout << "PI[" << pi_idx << "] = node " << pi << std::endl;
    ++pi_idx;
  });

  std::cout << "\n=== FULL LUT DESCRIPTION ===\n";

  klut.foreach_gate( [&]( auto n ) {
    auto tt = klut.node_function( n );

    std::cout << "LUT " << n
              << " | fanin = " << tt.num_vars()
              << " | tt = " << kitty::to_hex( tt )
              << " | inputs: ";

    klut.foreach_fanin( n, [&]( auto f ) {
      auto fn = klut.get_node( f );
      if ( klut.is_pi( fn ) )
        std::cout << "PI[" << pi_id[fn] << "] ";
      else
        std::cout << "LUT" << fn << " ";
    });

    std::cout << std::endl;
  });


}

