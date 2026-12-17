%% 4x4 systolic array: matrix-vector multiplication test
% if you want to change mode, go to line 59-60
% mode 0 = matrix-matrix mode
% mode 1 = matrix-vector mode

clearvars;

% Test matrix and vector
A = [
     1   2   3   4;
     5   6   7   8;
     9  10  11  12;
    13  14  15  16
];

x = [
    1;
    2;
    3;
    4
];

y_expected = A * x;

% Represent x as the first column of a 4x4 B matrix
% B_vector_mode = zeros(4,4);
% B_vector_mode(:,1) = x;

% Column 0 contains vector x.
% Columns 1~3 contain nonzero test data that mode=1 must block.
B_vector_mode = [
     1  11  21  31;
     2  12  22  32;
     3  13  23  33;
     4  14  24  34
];

% Simulation time
t = 0:30;

% Four A row streams and four B column streams
a_stream = zeros(length(t), 4);
b_stream = zeros(length(t), 4);

capture_data = zeros(length(t), 1);
capture_data(13) = 1;    % time = 12

unload_data = zeros(length(t), 1);
unload_data(14:28) = 1;     % time = 13~27

capture_var = make_input(t, capture_data);
unload_var  = make_input(t, unload_data);

for i = 1:4
    first_index = i + 1;

    % A row streams
    a_stream(first_index:first_index+3, i) = A(i, :)';

    % B column streams
    b_stream(first_index:first_index+3, i) = ...
        B_vector_mode(:, i);
end

% Common clear signal
clear_data = zeros(length(t), 1);
clear_data(1) = 1;

% mode_data = zeros(length(t), 1);  % 0: matrix-matrix mode
mode_data = ones(length(t), 1);   % 1: matrix-vector mode

% Create From Workspace structures
a0_var = make_input(t, a_stream(:,1));
a1_var = make_input(t, a_stream(:,2));
a2_var = make_input(t, a_stream(:,3));
a3_var = make_input(t, a_stream(:,4));

b0_var = make_input(t, b_stream(:,1));
b1_var = make_input(t, b_stream(:,2));
b2_var = make_input(t, b_stream(:,3));
b3_var = make_input(t, b_stream(:,4));

clear_var = make_input(t, clear_data);
mode_var  = make_input(t, mode_data);

disp("A =");
disp(A);

disp("x =");
disp(x);

disp("Expected y = A * x =");
disp(y_expected);

function s = make_input(t, values)
    s.time = t;
    s.signals.values = values(:);
    s.signals.dimensions = 1;
end