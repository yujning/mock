#include <catch.hpp>

#include <sstream>
#include <string>
#include <filesystem>
#include <fstream>
#include <mockturtle/io/bench_reader.hpp>
#include <mockturtle/networks/klut.hpp>

#include <lorina/bench.hpp>

#include <mockturtle/algorithms/klut_to_graph.hpp>
#include <mockturtle/networks/xag.hpp>
#include <mockturtle/algorithms/simulation.hpp>
#include <mockturtle/views/depth_view.hpp>
#include <kitty/constructors.hpp>

using namespace mockturtle;

TEST_CASE( "read a BENCH file into K-LUT network", "[bench_reader]" )
{
  klut_network klut;

  std::string file{ "INPUT(a)\n"
                    "INPUT(b)\n"
                    "INPUT(c)\n"
                    "OUTPUT(sum)\n"
                    "OUTPUT(carry)\n"
                    "sum = LUT 0x96 (a, b, c)\n"
                    "carry = LUT 0xe8 (a, b, c)\n" };

  std::istringstream in( file );
  auto const result = lorina::read_bench( in, bench_reader( klut ) );
  CHECK( result == lorina::return_code::success );

  CHECK( klut.size() == 7 );
  CHECK( klut.num_pis() == 3 );
  CHECK( klut.num_pos() == 2 );
  CHECK( klut.num_gates() == 2 );

  klut.foreach_po( [&]( auto const& f, auto i ) {
    switch ( i )
    {
    case 0:
      CHECK( klut.node_function( klut.get_node( f ) )._bits[0] == 0x96 );
      break;
    case 1:
      CHECK( klut.node_function( klut.get_node( f ) )._bits[0] == 0xe8 );
      break;
    }
  } );
}

//传入文件转为xag网络，并测试其深度
TEST_CASE( "BENCH to XAG", "[bench_reader1]" )
{
  auto const* env_path = std::getenv( "BENCH_FILE_PATH" );
  auto const bench_path = env_path != nullptr
                             ? std::filesystem::path{ env_path }
                             : std::filesystem::path{ __FILE__ }.parent_path() / "/home/yjn/also/build/1.bench";

  mockturtle::klut_network klut;
  auto result = lorina::read_bench( bench_path.string(), mockturtle::bench_reader( klut ) );
  REQUIRE( result == lorina::return_code::success );

  mockturtle::xag_network xag = mockturtle::convert_klut_to_graph<mockturtle::xag_network>( klut );

  CHECK( xag.num_pis() == 10);
  CHECK( xag.num_pos() == 1 );
  CHECK( xag.num_gates() == 9 );

  mockturtle::depth_view depth_xag{ xag };
  CHECK( depth_xag.depth() == 5u );


}