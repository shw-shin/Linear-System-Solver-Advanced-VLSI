%% 4x4 systolic array: matrix-vector multiplication test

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
B_vector_mode = zeros(4,4);
B_vector_mode(:,1) = x;

% Simulation time
t = [0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15];

a_stream = zeros(length(t), 4);
b_stream = zeros(length(t), 4);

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

disp("x =");
disp(x);

disp("Expected y = A * x =");
disp(y_expected);

function s = make_input(t, values)
    s.time = t;
    s.signals.values = values(:);
    s.signals.dimensions = 1;
end