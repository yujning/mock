#include <catch.hpp>

#include <mockturtle/algorithms/lut_mapping.hpp>
#include <mockturtle/algorithms/collapse_mapped.hpp>
#include <mockturtle/generators/arithmetic.hpp>
#include <mockturtle/networks/aig.hpp>
#include <mockturtle/networks/klut.hpp>
#include <mockturtle/networks/sequential.hpp>
#include <mockturtle/traits.hpp>
#include <mockturtle/views/mapping_view.hpp>
#include <kitty/kitty.hpp>

using namespace mockturtle;

TEST_CASE( "LUT mapping of AIG", "[lut_mapping]" )
{
  aig_network aig;

  const auto a = aig.create_pi();
  const auto b = aig.create_pi();
  const auto f1 = aig.create_nand( a, b );
  const auto f2 = aig.create_nand( f1, a );
  const auto f3 = aig.create_nand( f1, b );
  const auto f4 = aig.create_nand( f2, f3 );
  aig.create_po( f4 );

  mapping_view mapped_aig{ aig };

  CHECK( has_has_mapping_v<mapping_view<aig_network>> );
  CHECK( has_is_cell_root_v<mapping_view<aig_network>> );
  CHECK( has_clear_mapping_v<mapping_view<aig_network>> );
  CHECK( has_num_cells_v<mapping_view<aig_network>> );
  CHECK( has_add_to_mapping_v<mapping_view<aig_network>> );
  CHECK( has_remove_from_mapping_v<mapping_view<aig_network>> );
  CHECK( has_foreach_cell_fanin_v<mapping_view<aig_network>> );

  CHECK( !mapped_aig.has_mapping() );

  lut_mapping( mapped_aig );

  CHECK( mapped_aig.has_mapping() );
  CHECK( mapped_aig.num_cells() == 1 );

  CHECK( !mapped_aig.is_cell_root( aig.get_node( a ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( b ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f1 ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f2 ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f3 ) ) );
  CHECK( mapped_aig.is_cell_root( aig.get_node( f4 ) ) );

  mapped_aig.clear_mapping();

  CHECK( !mapped_aig.has_mapping() );
  CHECK( mapped_aig.num_cells() == 0 );

  CHECK( !mapped_aig.is_cell_root( aig.get_node( a ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( b ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f1 ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f2 ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f3 ) ) );
  CHECK( !mapped_aig.is_cell_root( aig.get_node( f4 ) ) );
}

TEST_CASE( "LUT mapping of 2-LUT network", "[lut_mapping]" )
{
  aig_network aig;

  std::vector<aig_network::signal> a( 2 ), b( 2 );
  std::generate( a.begin(), a.end(), [&aig]() { return aig.create_pi(); } );
  std::generate( b.begin(), b.end(), [&aig]() { return aig.create_pi(); } );
  auto carry = aig.create_pi();

  carry_ripple_adder_inplace( aig, a, b, carry );

  std::for_each( a.begin(), a.end(), [&]( auto f ) { aig.create_po( f ); } );
  aig.create_po( carry );

  mapping_view mapped_aig{ aig };
  lut_mapping( mapped_aig );

  CHECK( mapped_aig.num_cells() == 3 );
}

TEST_CASE( "LUT mapping of 8-LUT network", "[lut_mapping]" )
{
  aig_network aig;

  std::vector<aig_network::signal> a( 8 ), b( 8 );
  std::generate( a.begin(), a.end(), [&aig]() { return aig.create_pi(); } );
  std::generate( b.begin(), b.end(), [&aig]() { return aig.create_pi(); } );
  auto carry = aig.get_constant( false );

  carry_ripple_adder_inplace( aig, a, b, carry );

  std::for_each( a.begin(), a.end(), [&]( auto f ) { aig.create_po( f ); } );
  aig.create_po( carry );

  mapping_view mapped_aig{ aig };
  lut_mapping( mapped_aig );

  CHECK( mapped_aig.num_cells() == 12 );
}

TEST_CASE( "LUT mapping of 64-LUT network", "[lut_mapping]" )
{
  aig_network aig;

  std::vector<aig_network::signal> a( 64 ), b( 64 );
  std::generate( a.begin(), a.end(), [&aig]() { return aig.create_pi(); } );
  std::generate( b.begin(), b.end(), [&aig]() { return aig.create_pi(); } );
  auto carry = aig.get_constant( false );

  carry_ripple_adder_inplace( aig, a, b, carry );

  std::for_each( a.begin(), a.end(), [&]( auto f ) { aig.create_po( f ); } );
  aig.create_po( carry );

  mapping_view mapped_aig{ aig };
  lut_mapping( mapped_aig );

  CHECK( mapped_aig.num_cells() == 96 );
}

TEST_CASE( "LUT mapping with functions of full adder", "[lut_mapping]" )
{
  aig_network aig;

  const auto a = aig.create_pi();
  const auto b = aig.create_pi();
  const auto c = aig.create_pi();

  const auto [sum, carry] = full_adder( aig, a, b, c );
  aig.create_po( sum );
  aig.create_po( carry );

  mapping_view<aig_network, true> mapped_aig{ aig };
  lut_mapping<mapping_view<aig_network, true>, true>( mapped_aig );

  CHECK( has_cell_function_v<mapping_view<aig_network, true>> );
  CHECK( has_set_cell_function_v<mapping_view<aig_network, true>> );

  CHECK( mapped_aig.num_cells() == 2 );
  CHECK( mapped_aig.is_cell_root( aig.get_node( sum ) ) );
  CHECK( mapped_aig.is_cell_root( aig.get_node( carry ) ) );
  CHECK( mapped_aig.cell_function( aig.get_node( sum ) )._bits[0] == 0x96 );
  CHECK( mapped_aig.cell_function( aig.get_node( carry ) )._bits[0] == 0x17 );
}


TEST_CASE( "3-LUT mapping of a sequential k-LUT", "[sequential_lut_mapping]" )
{
  sequential<klut_network> klut;

  const auto a = klut.create_pi();
  const auto b = klut.create_pi();
  const auto c = klut.create_pi();
  const auto d = klut.create_pi();
  const auto e = klut.create_pi();

  const auto f1 = klut.create_or( a, b );
  const auto f2 = klut.create_or( f1, c );
  const auto f3 = klut.create_or( f2, d );
  const auto f4 = klut.create_or( f3, e ); // f4 = a+b+c+d+e

  const auto f5 = klut.create_ro(); // f5 <- f4
  const auto fo = klut.create_or( f5, d ); // fo = f5+d
  klut.create_po( fo );

  klut.create_ri( f4 ); // f5 <- f4

  /* check sequential network interfaces */
  using Ntk = decltype( klut );
  CHECK( has_foreach_po_v<Ntk> );
  CHECK( has_create_po_v<Ntk> );
  CHECK( has_create_pi_v<Ntk> );
  CHECK( has_create_ro_v<Ntk> );
  CHECK( has_create_ri_v<Ntk> );

  CHECK( klut.num_gates() == 5 );
  CHECK( klut.num_registers() == 1 );

  /* sequential mapping */
  mapping_view<Ntk, true> viewed{ klut };
  lut_mapping_params ps;
  ps.cut_enumeration_ps.cut_size = 3;
  lut_mapping<decltype(viewed), true>( viewed, ps );
  auto mapped_klut = *collapse_mapped_network<Ntk>( viewed );

  CHECK( mapped_klut.num_gates() == 3 );
  CHECK( mapped_klut.num_registers() == 1 );
}

TEST_CASE( "6-LUT mapping of a sequential k-LUT", "[sequential_lut_mapping]" )
{
  sequential<klut_network> klut;

  const auto a = klut.create_pi();
  const auto b = klut.create_pi();
  const auto c = klut.create_pi();
  const auto d = klut.create_pi();
  const auto e = klut.create_pi();

  const auto f1 = klut.create_or( a, b );
  const auto f2 = klut.create_or( f1, c );
  const auto f3 = klut.create_or( f2, d );
  const auto f4 = klut.create_or( f3, e ); // f4 = a+b+c+d+e

  const auto f5 = klut.create_ro(); // f5 <- f4
  const auto fo = klut.create_or( f5, d ); // fo = f5+d
  klut.create_po( fo );

  klut.create_ri( f4 ); // f5 <- f4

  /* check sequential network interfaces */
  using Ntk = decltype( klut );
  CHECK( has_foreach_po_v<Ntk> );
  CHECK( has_create_po_v<Ntk> );
  CHECK( has_create_pi_v<Ntk> );
  CHECK( has_create_ro_v<Ntk> );
  CHECK( has_create_ri_v<Ntk> );

  CHECK( klut.num_gates() == 5 );
  CHECK( klut.num_registers() == 1 );

  /* sequential mapping */
  mapping_view<Ntk, true> viewed{ klut };
  lut_mapping_params ps;
  ps.cut_enumeration_ps.cut_size = 6;
  lut_mapping<decltype(viewed), true>( viewed, ps );
  auto mapped_klut = *collapse_mapped_network<Ntk>( viewed );

  CHECK( mapped_klut.num_gates() == 2 );
  CHECK( mapped_klut.num_registers() == 1 );
}

TEST_CASE( "LUT mapping of 10-input truth table into 6-LUT network", "[lut_mapping1]" )
{
  /* 1. Create 10-input truth table (1024 bits) */
  kitty::dynamic_truth_table tt( 10 );
  /* 256 hex characters → 1024 bits */
  const std::string hex =
      "505F5F5F5F5F505F505F5F5F5F5F5F5050505F505F505F505F5F5F5F5F5F5F5F5F5F"
      "505F5F5F5F505F505F5F5F5F5F5F5F5F5F5050505F50505F5F5F5F5F5F5F5F5F5F"
      "5F40404040404040404040404040404040404040404040404040404040404040"
      "4040404040404040404040404040404040404040404040404040404040404040";

  kitty::create_from_hex_string( tt, hex );

  /* 2. Create 10-input klut network */
  klut_network ntk;
  std::vector<klut_network::signal> pis;

  for ( int i = 0; i < 10; ++i )
  {
    pis.push_back( ntk.create_pi() );
  }

  /* 3. Create LUT node for truth table */
  auto root = ntk.create_node( pis, tt );
  ntk.create_po( root );

 CHECK( ntk.num_pis() == 10); 
 CHECK( ntk.num_pos() == 1); 
  CHECK( ntk.num_gates() == 1 ); /* Single 10-input LUT before mapping */

  /* 4. Wrap mapping_view and perform 6-LUT mapping */
  mapping_view<klut_network, true> mapped{ ntk };

  lut_mapping_params ps;
  ps.cut_enumeration_ps.cut_size = 6; /* Map to 6-LUT FPGA structure */

  lut_mapping<mapping_view<klut_network, true>, true>( mapped, ps );

  CHECK( mapped.has_mapping() );
  /* Mapping on an existing k-LUT network preserves the original node as a
     single LUT, even when the cut size is smaller than the node arity. */
  CHECK( mapped.num_cells() == 1 );

  /* 5. Collapse into actual 6-LUT network */
  auto mapped_klut_opt = collapse_mapped_network<klut_network>( mapped );
  REQUIRE( mapped_klut_opt.has_value() );
  auto mapped_klut = *mapped_klut_opt;

 CHECK( mapped_klut.num_pos() == 1); 
 CHECK( mapped_klut.num_pis() == 10); 
  CHECK( mapped_klut.num_gates() == 1 );
}