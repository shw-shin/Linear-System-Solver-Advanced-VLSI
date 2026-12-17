%% 4x4 systolic array: matrix-matrix multiplication test

clearvars;

% Test matrices
A = [
     1   2   3   4;
     5   6   7   8;
     9  10  11  12;
    13  14  15  16
];

B = [
    1  0  2  1;
    0  1  3  2;
    1  1  0  3;
    2  0  1  1
];

C_expected = A * B;

% Simulation time
t = [0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15];

% Four A row streams and four B column streams
a_stream = zeros(length(t), 4);
b_stream = zeros(length(t), 4);

% clear occupies time 0.
% Row i and column i are delayed by i clock cycles.
for i = 1:4
    first_index = i + 1;

    % A row i enters from the left
    a_stream(first_index:first_index+3, i) = A(i, :)';

    % B column i enters from the top
    b_stream(first_index:first_index+3, i) = B(:, i);
end

% Common clear signal
clear_data = zeros(length(t), 1);
clear_data(1) = 1;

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

disp("A =");
disp(A);

disp("B =");
disp(B);

disp("Expected C = A * B =");
disp(C_expected);

function s = make_input(t, values)
    s.time = t;
    s.signals.values = values(:);
    s.signals.dimensions = 1;
end