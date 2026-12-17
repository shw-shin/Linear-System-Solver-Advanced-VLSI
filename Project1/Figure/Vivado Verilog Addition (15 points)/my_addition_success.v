// my_addition.v  -  ELEC 522 - Fall 2025
// 
// Use these signal names which match the pin constraints .xdc file given
// create a 4 bit unsigned adder using a behavioral description on Zedboard
// add values of sw3, sw2, sw1, sw0 to sw7, sw6, sw5, sw4
// sw0 switch0 is LSB of in_a; sw4 switch4 is LSB of in_b
// display output result in ld4, ld3, ld2, ld1, ld0
// ld4 LED0 is MSB. 

// the discribtion is for Zedboard, not AUP-ZU3
// therefore given .xdc file does not have values of sw3, sw2, sw1, sw0 to sw7, sw6, sw5, sw4

module my_addition ( PL_USER_SW, PL_USER_LED );
		         // d4, ld3, ld2, ld1, ld0, sw3, sw2, sw1, sw0 to sw7, sw6, sw5, sw4
		         // Cannot use these because they are not declared in zu3.xdc file.
		         // Instead, I can use PL_USER_SW, PL_USER_LED because they are declared in .xdc file.
	
	// declare port signals
	input [7:0] PL_USER_SW;
	output [7:0] PL_USER_LED;

	// declare vectors
	wire [3:0] in_a;
	wire [3:0] in_b; 
	wire [4:0] result; 
	
	// assign signals to vectors
	assign in_a = PL_USER_SW[3:0]; // switch0-3 will be the 4bit input a
	assign in_b = PL_USER_SW[7:4]; // switch7-4 will be the 4bit input b
	
	assign PL_USER_LED[4:0] = result; // because it is a 4bit adder, the result needs 5bit (4bit input + 1bit carry)
	assign PL_USER_LED[7:5] = 3'b000; // we dont need rest of LED, so turn them off
	
	// Add the two four bit numbers; max is 30 or in binary 11110
	assign result = {1'b0+in_a} + {1'b0+in_b};
	// because result is 5bit and inputs are 4bit, we need additional 1bit MSB to add
  
endmodule
