-- Generated from Simulink block systolic_array/PE_00
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_00 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_00;
architecture structural of systolic_array_pe_00 is 
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal gateway_in_b0_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_a0_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal ce_net : std_logic;
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  gateway_in_a0_net <= in_a;
  gateway_in_clear_net <= clear;
  gateway_in_b0_net <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => gateway_in_a0_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => gateway_in_b0_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => gateway_in_a0_net,
    b => gateway_in_b0_net,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_01
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_01 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_01;
architecture structural of systolic_array_pe_01 is 
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_b1_y_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal ce_net : std_logic;
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  mux_b1_y_net <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_b1_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => mux_b1_y_net,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_02
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_02 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_02;
architecture structural of systolic_array_pe_02 is 
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal mux_b2_y_net : std_logic_vector( 16-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  mux_b2_y_net <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_b2_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => mux_b2_y_net,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_03
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_03 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_03;
architecture structural of systolic_array_pe_03 is 
  signal clk_net : std_logic;
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal mux_b3_y_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal ce_net : std_logic;
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  mux_b3_y_net <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_b3_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => mux_b3_y_net,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_10
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_10 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_10;
architecture structural of systolic_array_pe_10 is 
  signal ce_net : std_logic;
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_a1_net : std_logic_vector( 16-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  gateway_in_a1_net <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => gateway_in_a1_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => gateway_in_a1_net,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_11
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_11 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_11;
architecture structural of systolic_array_pe_11 is 
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal clk_net : std_logic;
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_12
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_12 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_12;
architecture structural of systolic_array_pe_12 is 
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal clk_net : std_logic;
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_13
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_13 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_13;
architecture structural of systolic_array_pe_13 is 
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_20
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_20 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_20;
architecture structural of systolic_array_pe_20 is 
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal gateway_in_a2_net : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  gateway_in_a2_net <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => gateway_in_a2_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => gateway_in_a2_net,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_21
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_21 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_21;
architecture structural of systolic_array_pe_21 is 
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_22
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_22 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_22;
architecture structural of systolic_array_pe_22 is 
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal clk_net : std_logic;
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_23
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_23 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_c : out std_logic_vector( 32-1 downto 0 );
    out_b : out std_logic_vector( 16-1 downto 0 )
  );
end systolic_array_pe_23;
architecture structural of systolic_array_pe_23 is 
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal clk_net : std_logic;
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
begin
  out_c <= delay_c_q_net;
  out_b <= delay_b_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_b : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_b_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_30
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_30 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_pe_30;
architecture structural of systolic_array_pe_30 is 
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_a3_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  gateway_in_a3_net <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => gateway_in_a3_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => gateway_in_a3_net,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_31
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_31 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_pe_31;
architecture structural of systolic_array_pe_31 is 
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal ce_net : std_logic;
  signal clk_net : std_logic;
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_32
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_32 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_a : out std_logic_vector( 16-1 downto 0 );
    out_c : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_pe_32;
architecture structural of systolic_array_pe_32 is 
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
begin
  out_a <= delay_a_q_net;
  out_c <= delay_c_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_a : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 16
  )
  port map (
    en => '1',
    rst => '0',
    d => delay_a_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    q => delay_a_q_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/PE_33
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_pe_33 is
  port (
    in_a : in std_logic_vector( 16-1 downto 0 );
    clear : in std_logic_vector( 1-1 downto 0 );
    in_b : in std_logic_vector( 16-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    out_c : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_pe_33;
architecture structural of systolic_array_pe_33 is 
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal constant_0_op_net : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal mult_p_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal addsub_s_net : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
begin
  out_c <= delay_c_q_net;
  delay_a_q_net_x0 <= in_a;
  gateway_in_clear_net <= clear;
  delay_b_q_net_x0 <= in_b;
  clk_net <= clk_1;
  ce_net <= ce_1;
  addsub : entity xil_defaultlib.systolic_array_xladdsub 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 32,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 32,
    c_has_c_out => 0,
    c_latency => 0,
    c_output_width => 33,
    core_name0 => "systolic_array_c_addsub_v12_0_i0",
    extra_registers => 0,
    full_s_arith => 2,
    full_s_width => 33,
    latency => 0,
    overflow => 2,
    quantization => 1,
    s_arith => xlSigned,
    s_bin_pt => 0,
    s_width => 32
  )
  port map (
    clr => '0',
    en => "1",
    a => delay_c_q_net,
    b => mult_p_net,
    clk => clk_net,
    ce => ce_net,
    s => addsub_s_net
  );
  constant_0 : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant_0_op_net
  );
  delay_c : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_c_q_net
  );
  mult : entity xil_defaultlib.systolic_array_xlmult 
  generic map (
    a_arith => xlSigned,
    a_bin_pt => 0,
    a_width => 16,
    b_arith => xlSigned,
    b_bin_pt => 0,
    b_width => 16,
    c_a_type => 0,
    c_a_width => 16,
    c_b_type => 0,
    c_b_width => 16,
    c_baat => 16,
    c_output_width => 32,
    c_type => 0,
    core_name0 => "systolic_array_mult_gen_v12_0_i0",
    extra_registers => 0,
    multsign => 2,
    overflow => 2,
    p_arith => xlSigned,
    p_bin_pt => 0,
    p_width => 32,
    quantization => 1
  )
  port map (
    clr => '0',
    core_clr => '1',
    en => "1",
    rst => "0",
    a => delay_a_q_net_x0,
    b => delay_b_q_net_x0,
    clk => clk_net,
    ce => ce_net,
    core_clk => clk_net,
    core_ce => ce_net,
    p => mult_p_net
  );
  mux : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_clear_net,
    d0 => addsub_s_net,
    d1 => constant_0_op_net,
    y => mux_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_00
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_00 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_00;
architecture structural of systolic_array_resultreg_00 is 
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal clk_net : std_logic;
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_01
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_01 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_01;
architecture structural of systolic_array_resultreg_01 is 
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal clk_net : std_logic;
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_02
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_02 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_02;
architecture structural of systolic_array_resultreg_02 is 
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_03
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_03 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_03;
architecture structural of systolic_array_resultreg_03 is 
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_10
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_10 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_10;
architecture structural of systolic_array_resultreg_10 is 
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_11
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_11 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_11;
architecture structural of systolic_array_resultreg_11 is 
  signal ce_net : std_logic;
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net_x0 <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => delay_result_q_net_x0,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_12
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_12 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_12;
architecture structural of systolic_array_resultreg_12 is 
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net_x0 <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => delay_result_q_net_x0,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_13
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_13 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_13;
architecture structural of systolic_array_resultreg_13 is 
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal clk_net : std_logic;
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net_x0 <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => delay_result_q_net_x0,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_20
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_20 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_20;
architecture structural of systolic_array_resultreg_20 is 
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_21
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_21 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_21;
architecture structural of systolic_array_resultreg_21 is 
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_22
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_22 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_22;
architecture structural of systolic_array_resultreg_22 is 
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal clk_net : std_logic;
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_23
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_23 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_23;
architecture structural of systolic_array_resultreg_23 is 
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net_x0;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net_x0
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net_x0,
    d1 => delay_result_q_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_30
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_30 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_30;
architecture structural of systolic_array_resultreg_30 is 
  signal ce_net : std_logic;
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal constant0_shift_in_op_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  constant0_shift_in_op_net <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => constant0_shift_in_op_net,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_31
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_31 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_31;
architecture structural of systolic_array_resultreg_31 is 
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal clk_net : std_logic;
  signal ce_net : std_logic;
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net_x0 <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => delay_result_q_net_x0,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_32
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_32 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_32;
architecture structural of systolic_array_resultreg_32 is 
  signal clk_net : std_logic;
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net_x0 <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => delay_result_q_net_x0,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array/ResultReg_33
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_resultreg_33 is
  port (
    capture : in std_logic_vector( 1-1 downto 0 );
    unload : in std_logic_vector( 1-1 downto 0 );
    local_c : in std_logic_vector( 32-1 downto 0 );
    shift_in : in std_logic_vector( 32-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    q : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_resultreg_33;
architecture structural of systolic_array_resultreg_33 is 
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal clk_net : std_logic;
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal mux_unload_y_net : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal mux_capture_y_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
begin
  q <= delay_result_q_net;
  gateway_in_capture_net <= capture;
  gateway_in_unload_net <= unload;
  delay_c_q_net <= local_c;
  delay_result_q_net_x0 <= shift_in;
  clk_net <= clk_1;
  ce_net <= ce_1;
  delay_result : entity xil_defaultlib.systolic_array_xldelay 
  generic map (
    latency => 1,
    reg_retiming => 0,
    reset => 0,
    width => 32
  )
  port map (
    en => '1',
    rst => '0',
    d => mux_capture_y_net,
    clk => clk_net,
    ce => ce_net,
    q => delay_result_q_net
  );
  mux_capture : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_capture_net,
    d0 => mux_unload_y_net,
    d1 => delay_c_q_net,
    y => mux_capture_y_net
  );
  mux_unload : entity xil_defaultlib.sysgen_mux_57db2b1405 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_unload_net,
    d0 => delay_result_q_net,
    d1 => delay_result_q_net_x0,
    y => mux_unload_y_net
  );
end structural;
-- Generated from Simulink block systolic_array_struct
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_struct is
  port (
    gateway_in_a0 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_a1 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_a2 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_a3 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_b0 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_b1 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_b2 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_b3 : in std_logic_vector( 16-1 downto 0 );
    gateway_in_capture : in std_logic_vector( 1-1 downto 0 );
    gateway_in_clear : in std_logic_vector( 1-1 downto 0 );
    gateway_in_mode : in std_logic_vector( 1-1 downto 0 );
    gateway_in_unload : in std_logic_vector( 1-1 downto 0 );
    clk_1 : in std_logic;
    ce_1 : in std_logic;
    gateway_out_serial_c : out std_logic_vector( 32-1 downto 0 )
  );
end systolic_array_struct;
architecture structural of systolic_array_struct is 
  signal gateway_in_a1_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_capture_net : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_a3_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_a2_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_b1_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_a0_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_b0_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_b2_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_b3_net : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear_net : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_mode_net : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_unload_net : std_logic_vector( 1-1 downto 0 );
  signal delay_result_q_net_x14 : std_logic_vector( 32-1 downto 0 );
  signal clk_net : std_logic;
  signal delay_c_q_net_x8 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x1 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x1 : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x13 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x9 : std_logic_vector( 32-1 downto 0 );
  signal mux_b2_y_net : std_logic_vector( 16-1 downto 0 );
  signal delay_result_q_net_x12 : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x2 : std_logic_vector( 16-1 downto 0 );
  signal delay_result_q_net_x11 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x7 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net_x7 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x14 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x10 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x11 : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x7 : std_logic_vector( 16-1 downto 0 );
  signal delay_result_q_net_x13 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x6 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x4 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net_x12 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x10 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net_x13 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net_x14 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net_x6 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x6 : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x0 : std_logic_vector( 16-1 downto 0 );
  signal delay_result_q_net_x9 : std_logic_vector( 32-1 downto 0 );
  signal ce_net : std_logic;
  signal delay_result_q_net_x8 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x5 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x13 : std_logic_vector( 16-1 downto 0 );
  signal mux_b1_y_net : std_logic_vector( 16-1 downto 0 );
  signal delay_result_q_net_x4 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x3 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x3 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x5 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x10 : std_logic_vector( 16-1 downto 0 );
  signal delay_result_q_net_x2 : std_logic_vector( 32-1 downto 0 );
  signal delay_b_q_net_x6 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x4 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x3 : std_logic_vector( 32-1 downto 0 );
  signal delay_c_q_net_x2 : std_logic_vector( 32-1 downto 0 );
  signal mux_b3_y_net : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x11 : std_logic_vector( 32-1 downto 0 );
  signal constant0_shift_in_op_net : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x1 : std_logic_vector( 32-1 downto 0 );
  signal delay_result_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal delay_a_q_net_x2 : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x3 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x8 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x1 : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x5 : std_logic_vector( 16-1 downto 0 );
  signal delay_a_q_net_x9 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x14 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x12 : std_logic_vector( 16-1 downto 0 );
  signal delay_b_q_net_x5 : std_logic_vector( 16-1 downto 0 );
  signal delay_c_q_net_x0 : std_logic_vector( 32-1 downto 0 );
  signal constant0_b3_op_net : std_logic_vector( 16-1 downto 0 );
  signal constant0_b1_op_net : std_logic_vector( 16-1 downto 0 );
  signal constant0_b2_op_net : std_logic_vector( 16-1 downto 0 );
begin
  gateway_in_a0_net <= gateway_in_a0;
  gateway_in_a1_net <= gateway_in_a1;
  gateway_in_a2_net <= gateway_in_a2;
  gateway_in_a3_net <= gateway_in_a3;
  gateway_in_b0_net <= gateway_in_b0;
  gateway_in_b1_net <= gateway_in_b1;
  gateway_in_b2_net <= gateway_in_b2;
  gateway_in_b3_net <= gateway_in_b3;
  gateway_in_capture_net <= gateway_in_capture;
  gateway_in_clear_net <= gateway_in_clear;
  gateway_in_mode_net <= gateway_in_mode;
  gateway_in_unload_net <= gateway_in_unload;
  gateway_out_serial_c <= delay_result_q_net_x14;
  clk_net <= clk_1;
  ce_net <= ce_1;
  pe_00 : entity xil_defaultlib.systolic_array_pe_00 
  port map (
    in_a => gateway_in_a0_net,
    clear => gateway_in_clear_net,
    in_b => gateway_in_b0_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x7,
    out_c => delay_c_q_net_x7,
    out_b => delay_b_q_net_x6
  );
  pe_01 : entity xil_defaultlib.systolic_array_pe_01 
  port map (
    in_a => delay_a_q_net_x7,
    clear => gateway_in_clear_net,
    in_b => mux_b1_y_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x6,
    out_c => delay_c_q_net_x6,
    out_b => delay_b_q_net_x5
  );
  pe_02 : entity xil_defaultlib.systolic_array_pe_02 
  port map (
    in_a => delay_a_q_net_x6,
    clear => gateway_in_clear_net,
    in_b => mux_b2_y_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x5,
    out_c => delay_c_q_net_x5,
    out_b => delay_b_q_net_x4
  );
  pe_03 : entity xil_defaultlib.systolic_array_pe_03 
  port map (
    in_a => delay_a_q_net_x5,
    clear => gateway_in_clear_net,
    in_b => mux_b3_y_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_c => delay_c_q_net_x4,
    out_b => delay_b_q_net_x8
  );
  pe_10 : entity xil_defaultlib.systolic_array_pe_10 
  port map (
    in_a => gateway_in_a1_net,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x6,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x3,
    out_c => delay_c_q_net_x3,
    out_b => delay_b_q_net_x3
  );
  pe_11 : entity xil_defaultlib.systolic_array_pe_11 
  port map (
    in_a => delay_a_q_net_x3,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x5,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x2,
    out_c => delay_c_q_net_x2,
    out_b => delay_b_q_net_x2
  );
  pe_12 : entity xil_defaultlib.systolic_array_pe_12 
  port map (
    in_a => delay_a_q_net_x2,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x4,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x1,
    out_c => delay_c_q_net_x1,
    out_b => delay_b_q_net_x1
  );
  pe_13 : entity xil_defaultlib.systolic_array_pe_13 
  port map (
    in_a => delay_a_q_net_x1,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x8,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_c => delay_c_q_net_x0,
    out_b => delay_b_q_net_x0
  );
  pe_20 : entity xil_defaultlib.systolic_array_pe_20 
  port map (
    in_a => gateway_in_a2_net,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x3,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net,
    out_c => delay_c_q_net,
    out_b => delay_b_q_net
  );
  pe_21 : entity xil_defaultlib.systolic_array_pe_21 
  port map (
    in_a => delay_a_q_net,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x2,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x14,
    out_c => delay_c_q_net_x14,
    out_b => delay_b_q_net_x14
  );
  pe_22 : entity xil_defaultlib.systolic_array_pe_22 
  port map (
    in_a => delay_a_q_net_x14,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x1,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x13,
    out_c => delay_c_q_net_x13,
    out_b => delay_b_q_net_x13
  );
  pe_23 : entity xil_defaultlib.systolic_array_pe_23 
  port map (
    in_a => delay_a_q_net_x13,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x0,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_c => delay_c_q_net_x12,
    out_b => delay_b_q_net_x12
  );
  pe_30 : entity xil_defaultlib.systolic_array_pe_30 
  port map (
    in_a => gateway_in_a3_net,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x11,
    out_c => delay_c_q_net_x11
  );
  pe_31 : entity xil_defaultlib.systolic_array_pe_31 
  port map (
    in_a => delay_a_q_net_x11,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x14,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x10,
    out_c => delay_c_q_net_x10
  );
  pe_32 : entity xil_defaultlib.systolic_array_pe_32 
  port map (
    in_a => delay_a_q_net_x10,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x13,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_a => delay_a_q_net_x9,
    out_c => delay_c_q_net_x9
  );
  pe_33 : entity xil_defaultlib.systolic_array_pe_33 
  port map (
    in_a => delay_a_q_net_x9,
    clear => gateway_in_clear_net,
    in_b => delay_b_q_net_x12,
    clk_1 => clk_net,
    ce_1 => ce_net,
    out_c => delay_c_q_net_x8
  );
  resultreg_00 : entity xil_defaultlib.systolic_array_resultreg_00 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x7,
    shift_in => delay_result_q_net_x13,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x14
  );
  resultreg_01 : entity xil_defaultlib.systolic_array_resultreg_01 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x6,
    shift_in => delay_result_q_net_x12,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x13
  );
  resultreg_02 : entity xil_defaultlib.systolic_array_resultreg_02 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x5,
    shift_in => delay_result_q_net_x11,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x12
  );
  resultreg_03 : entity xil_defaultlib.systolic_array_resultreg_03 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x4,
    shift_in => delay_result_q_net_x7,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x11
  );
  resultreg_10 : entity xil_defaultlib.systolic_array_resultreg_10 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x3,
    shift_in => delay_result_q_net_x6,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x10
  );
  resultreg_11 : entity xil_defaultlib.systolic_array_resultreg_11 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x2,
    shift_in => delay_result_q_net_x10,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x9
  );
  resultreg_12 : entity xil_defaultlib.systolic_array_resultreg_12 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x1,
    shift_in => delay_result_q_net_x9,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x8
  );
  resultreg_13 : entity xil_defaultlib.systolic_array_resultreg_13 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x0,
    shift_in => delay_result_q_net_x8,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x7
  );
  resultreg_20 : entity xil_defaultlib.systolic_array_resultreg_20 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net,
    shift_in => delay_result_q_net_x5,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x6
  );
  resultreg_21 : entity xil_defaultlib.systolic_array_resultreg_21 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x14,
    shift_in => delay_result_q_net_x4,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x5
  );
  resultreg_22 : entity xil_defaultlib.systolic_array_resultreg_22 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x13,
    shift_in => delay_result_q_net_x3,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x4
  );
  resultreg_23 : entity xil_defaultlib.systolic_array_resultreg_23 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x12,
    shift_in => delay_result_q_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x3
  );
  resultreg_30 : entity xil_defaultlib.systolic_array_resultreg_30 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x11,
    shift_in => constant0_shift_in_op_net,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x2
  );
  resultreg_31 : entity xil_defaultlib.systolic_array_resultreg_31 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x10,
    shift_in => delay_result_q_net_x2,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x1
  );
  resultreg_32 : entity xil_defaultlib.systolic_array_resultreg_32 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x9,
    shift_in => delay_result_q_net_x1,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net_x0
  );
  resultreg_33 : entity xil_defaultlib.systolic_array_resultreg_33 
  port map (
    capture => gateway_in_capture_net,
    unload => gateway_in_unload_net,
    local_c => delay_c_q_net_x8,
    shift_in => delay_result_q_net_x0,
    clk_1 => clk_net,
    ce_1 => ce_net,
    q => delay_result_q_net
  );
  constant0_b1 : entity xil_defaultlib.sysgen_constant_9c8fda6b7c 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant0_b1_op_net
  );
  constant0_b2 : entity xil_defaultlib.sysgen_constant_9c8fda6b7c 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant0_b2_op_net
  );
  constant0_b3 : entity xil_defaultlib.sysgen_constant_9c8fda6b7c 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant0_b3_op_net
  );
  constant0_shift_in : entity xil_defaultlib.sysgen_constant_0a4fca769b 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    op => constant0_shift_in_op_net
  );
  mux_b1 : entity xil_defaultlib.sysgen_mux_27058d460d 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_mode_net,
    d0 => gateway_in_b1_net,
    d1 => constant0_b1_op_net,
    y => mux_b1_y_net
  );
  mux_b2 : entity xil_defaultlib.sysgen_mux_27058d460d 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_mode_net,
    d0 => gateway_in_b2_net,
    d1 => constant0_b2_op_net,
    y => mux_b2_y_net
  );
  mux_b3 : entity xil_defaultlib.sysgen_mux_27058d460d 
  port map (
    clk => '0',
    ce => '0',
    clr => '0',
    sel => gateway_in_mode_net,
    d0 => gateway_in_b3_net,
    d1 => constant0_b3_op_net,
    y => mux_b3_y_net
  );
end structural;
-- Generated from Simulink block 
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array_default_clock_driver is
  port (
    systolic_array_sysclk : in std_logic;
    systolic_array_sysce : in std_logic;
    systolic_array_sysclr : in std_logic;
    systolic_array_clk1 : out std_logic;
    systolic_array_ce1 : out std_logic
  );
end systolic_array_default_clock_driver;
architecture structural of systolic_array_default_clock_driver is 
begin
  clockdriver : entity xil_defaultlib.xlclockdriver 
  generic map (
    period => 1,
    log_2_period => 1
  )
  port map (
    sysclk => systolic_array_sysclk,
    sysce => systolic_array_sysce,
    sysclr => systolic_array_sysclr,
    clk => systolic_array_clk1,
    ce => systolic_array_ce1
  );
end structural;
-- Generated from Simulink block 
library IEEE;
use IEEE.std_logic_1164.all;
library xil_defaultlib;
use xil_defaultlib.conv_pkg.all;
entity systolic_array is
  port (
    clk : in std_logic;
    systolic_array_aresetn : in std_logic;
    systolic_array_s_axi_awaddr : in std_logic_vector( 6-1 downto 0 );
    systolic_array_s_axi_awvalid : in std_logic;
    systolic_array_s_axi_wdata : in std_logic_vector( 32-1 downto 0 );
    systolic_array_s_axi_wstrb : in std_logic_vector( 4-1 downto 0 );
    systolic_array_s_axi_wvalid : in std_logic;
    systolic_array_s_axi_bready : in std_logic;
    systolic_array_s_axi_araddr : in std_logic_vector( 6-1 downto 0 );
    systolic_array_s_axi_arvalid : in std_logic;
    systolic_array_s_axi_rready : in std_logic;
    systolic_array_s_axi_awready : out std_logic;
    systolic_array_s_axi_wready : out std_logic;
    systolic_array_s_axi_bresp : out std_logic_vector( 2-1 downto 0 );
    systolic_array_s_axi_bvalid : out std_logic;
    systolic_array_s_axi_arready : out std_logic;
    systolic_array_s_axi_rdata : out std_logic_vector( 32-1 downto 0 );
    systolic_array_s_axi_rresp : out std_logic_vector( 2-1 downto 0 );
    systolic_array_s_axi_rvalid : out std_logic
  );
end systolic_array;
architecture structural of systolic_array is 
  attribute core_generation_info : string;
  attribute core_generation_info of structural : architecture is "systolic_array,sysgen_core_2024_2,{,compilation=IP Catalog,block_icon_display=Default,family=zynquplus,part=xczu3eg,speed=-2-e,package=sfvc784,synthesis_language=vhdl,hdl_library=xil_defaultlib,synthesis_strategy=Vivado Synthesis Defaults,implementation_strategy=Vivado Implementation Defaults,testbench=0,interface_doc=0,ce_clr=0,clock_period=10,system_simulink_period=1,waveform_viewer=0,axilite_interface=1,ip_catalog_plugin=0,hwcosim_burst_mode=0,simulation_time=50,addsub=16,constant=20,delay=64,mult=16,mux=51,}";
  signal gateway_in_a1 : std_logic_vector( 16-1 downto 0 );
  signal clk_1_net : std_logic;
  signal gateway_in_a3 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_mode : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_unload : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_b0 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_b1 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_b3 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_a0 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_capture : std_logic_vector( 1-1 downto 0 );
  signal ce_1_net : std_logic;
  signal gateway_out_serial_c : std_logic_vector( 32-1 downto 0 );
  signal gateway_in_b2 : std_logic_vector( 16-1 downto 0 );
  signal gateway_in_clear : std_logic_vector( 1-1 downto 0 );
  signal gateway_in_a2 : std_logic_vector( 16-1 downto 0 );
  signal clk_net : std_logic;
  signal gateway_in_step : std_logic_vector(0 downto 0);
  signal step_previous : std_logic := '0';
  signal step_pulse : std_logic := '0';
begin
  systolic_array_axi_lite_interface : entity xil_defaultlib.systolic_array_axi_lite_interface 
  port map (
    gateway_out_serial_c => gateway_out_serial_c,
    systolic_array_s_axi_awaddr => systolic_array_s_axi_awaddr,
    systolic_array_s_axi_awvalid => systolic_array_s_axi_awvalid,
    systolic_array_s_axi_wdata => systolic_array_s_axi_wdata,
    systolic_array_s_axi_wstrb => systolic_array_s_axi_wstrb,
    systolic_array_s_axi_wvalid => systolic_array_s_axi_wvalid,
    systolic_array_s_axi_bready => systolic_array_s_axi_bready,
    systolic_array_s_axi_araddr => systolic_array_s_axi_araddr,
    systolic_array_s_axi_arvalid => systolic_array_s_axi_arvalid,
    systolic_array_s_axi_rready => systolic_array_s_axi_rready,
    systolic_array_aresetn => systolic_array_aresetn,
    systolic_array_aclk => clk,
    gateway_in_unload => gateway_in_unload,
    gateway_in_mode => gateway_in_mode,
    gateway_in_clear => gateway_in_clear,
    gateway_in_capture => gateway_in_capture,
    gateway_in_b3 => gateway_in_b3,
    gateway_in_b2 => gateway_in_b2,
    gateway_in_b1 => gateway_in_b1,
    gateway_in_b0 => gateway_in_b0,
    gateway_in_a3 => gateway_in_a3,
    gateway_in_a2 => gateway_in_a2,
    gateway_in_a1 => gateway_in_a1,
    gateway_in_a0 => gateway_in_a0,
    gateway_in_step => gateway_in_step,
    systolic_array_s_axi_awready => systolic_array_s_axi_awready,
    systolic_array_s_axi_wready => systolic_array_s_axi_wready,
    systolic_array_s_axi_bresp => systolic_array_s_axi_bresp,
    systolic_array_s_axi_bvalid => systolic_array_s_axi_bvalid,
    systolic_array_s_axi_arready => systolic_array_s_axi_arready,
    systolic_array_s_axi_rdata => systolic_array_s_axi_rdata,
    systolic_array_s_axi_rresp => systolic_array_s_axi_rresp,
    systolic_array_s_axi_rvalid => systolic_array_s_axi_rvalid,
    clk => clk_net
  );
  step_pulse_process : process(clk)
  begin
    if rising_edge(clk) then
      if systolic_array_aresetn = '0' then
        step_previous <= '0';
        step_pulse <= '0';
      else
        step_pulse <= gateway_in_step(0) xor step_previous;
        step_previous <= gateway_in_step(0);
      end if;
    end if;
  end process;
  systolic_array_default_clock_driver : entity xil_defaultlib.systolic_array_default_clock_driver 
  port map (
    systolic_array_sysclk => clk_net,
    systolic_array_sysce => step_pulse,
    systolic_array_sysclr => '0',
    systolic_array_clk1 => clk_1_net,
    systolic_array_ce1 => ce_1_net
  );
  systolic_array_struct : entity xil_defaultlib.systolic_array_struct 
  port map (
    gateway_in_a0 => gateway_in_a0,
    gateway_in_a1 => gateway_in_a1,
    gateway_in_a2 => gateway_in_a2,
    gateway_in_a3 => gateway_in_a3,
    gateway_in_b0 => gateway_in_b0,
    gateway_in_b1 => gateway_in_b1,
    gateway_in_b2 => gateway_in_b2,
    gateway_in_b3 => gateway_in_b3,
    gateway_in_capture => gateway_in_capture,
    gateway_in_clear => gateway_in_clear,
    gateway_in_mode => gateway_in_mode,
    gateway_in_unload => gateway_in_unload,
    clk_1 => clk_1_net,
    ce_1 => ce_1_net,
    gateway_out_serial_c => gateway_out_serial_c
  );
end structural;
