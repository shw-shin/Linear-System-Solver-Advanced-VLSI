%% 4x4 systolic array: two pipelined matrix-matrix multiplications

clearvars;

% First matrix multiplication
A1 = [
     1   2   3   4;
     5   6   7   8;
     9  10  11  12;
    13  14  15  16
];

B1 = [
    1  0  2  1;
    0  1  3  2;
    1  1  0  3;
    2  0  1  1
];

% Second matrix multiplication: different data for independent verification
A2 = [
    2  1  0  3;
    1  0  2  1;
    3  2  1  0;
    0  1  3  2
];

B2 = [
    1  2  0  1;
    2  1  1  0;
    0  3  2  1;
    1  0  1  2
];

C1_expected = A1 * B1;
C2_expected = A2 * B2;

% Simulation time. The second serialized result finishes at time 44.
t = 0:46;

% Four A row streams and four B column streams
a_stream = zeros(length(t), 4);
b_stream = zeros(length(t), 4);

% Operation 1 starts at time 1.
first_start_time = 1;

% Operation 2 starts at time 14 while operation 1 is being unloaded.
second_start_time = 14;

for i = 1:4
    row_col_delay = i - 1;

    first_index = first_start_time + row_col_delay + 1;
    a_stream(first_index:first_index+3, i) = A1(i, :)';
    b_stream(first_index:first_index+3, i) = B1(:, i);

    second_index = second_start_time + row_col_delay + 1;
    a_stream(second_index:second_index+3, i) = A2(i, :)';
    b_stream(second_index:second_index+3, i) = B2(:, i);
end

% Control signals
clear_data = zeros(length(t), 1);
clear_data([1, 14]) = 1;          % time 0 and time 13

capture_data = zeros(length(t), 1);
capture_data([13, 29]) = 1;       % time 12 and time 28

unload_data = zeros(length(t), 1);
unload_data(14:28) = 1;           % time 13 through 27
unload_data(30:44) = 1;           % time 29 through 43

mode_data = zeros(length(t), 1);  % 0: matrix-matrix mode

% Create From Workspace structures
a0_var = make_input(t, a_stream(:,1));
a1_var = make_input(t, a_stream(:,2));
a2_var = make_input(t, a_stream(:,3));
a3_var = make_input(t, a_stream(:,4));

b0_var = make_input(t, b_stream(:,1));
b1_var = make_input(t, b_stream(:,2));
b2_var = make_input(t, b_stream(:,3));
b3_var = make_input(t, b_stream(:,4));

clear_var   = make_input(t, clear_data);
capture_var = make_input(t, capture_data);
unload_var  = make_input(t, unload_data);
mode_var    = make_input(t, mode_data);

% Expected serialized result order for the implemented snake chain:
% C00, C01, C02, C03, C13, C12, C11, C10,
% C20, C21, C22, C23, C33, C32, C31, C30
snake_indices = [
    1 1;
    1 2;
    1 3;
    1 4;
    2 4;
    2 3;
    2 2;
    2 1;
    3 1;
    3 2;
    3 3;
    3 4;
    4 4;
    4 3;
    4 2;
    4 1
];

serial1_expected = snake_values(C1_expected, snake_indices);
serial2_expected = snake_values(C2_expected, snake_indices);

% Full expected serial waveform at the valid output times.
serial_expected = zeros(length(t), 1);
serial_expected(14:29) = serial1_expected;  % time 13 through 28
serial_expected(30:45) = serial2_expected;  % time 29 through 44

disp("First expected result C1 = A1 * B1:");
disp(C1_expected);

disp("Second expected result C2 = A2 * B2:");
disp(C2_expected);

disp("Expected first serial output, time 13 through 28:");
disp(serial1_expected');

disp("Expected second serial output, time 29 through 44:");
disp(serial2_expected');

function s = make_input(t, values)
    s.time = t;
    s.signals.values = values(:);
    s.signals.dimensions = 1;
end

function values = snake_values(C, indices)
    values = zeros(size(indices, 1), 1);
    for k = 1:size(indices, 1)
        values(k) = C(indices(k,1), indices(k,2));
    end
end
