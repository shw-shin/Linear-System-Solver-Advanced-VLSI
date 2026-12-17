%% ELEC 522 Project 6 - Step 2: datasets, range analysis, fixed-point emulation
% File  : src/matlab/range_analysis.m
% Origin: NEW. Dataset sources:
%   1: Reference/Ref_example/Project6_Linear_Solver_Notes/QR_fraction_example_*.txt, Linear2.m
%   2: Reference/Ref_example/Project6_Linear_Solver_Notes/Linear1.m (scaled by 1/4)
%   3: Reference/Ref_Project5/Part1 mixed-sign test matrix (b = A*x_true)
%
% For each of the three verification datasets this script:
%   1. computes the MATLAB double reference (A\b, qr, cond, residual),
%   2. runs a double-precision Givens QR solver that follows the Project 5
%      ATSA elimination order and records every intermediate value the
%      hardware will hold (Q^T, R, mat-vec partial sums, back-substitution
%      updates, x),
%   3. checks those ranges against ap_fixed<16,4> and ap_fixed<16,3>,
%   4. emulates the fixed-point pipeline in both formats (quantize after
%      every stored result, AP_RND + AP_SAT, wide mat-vec accumulator) and
%      reports the solution error.
%
% Outputs (in ./out):
%   range_analysis_results.txt  console log
%   range_table.csv             max |value| per quantity / format check
%   error_table.csv             fixed-point solution error per format
%   datasets.h                  inputs + MATLAB reference for ARM / HLS tests
%
% Limits: CORDIC iteration error is NOT modeled (rotations are exact, then
% quantized). Hardware results are compared to this emulation later.

clear; clc;
here   = fileparts(mfilename('fullpath'));
outdir = fullfile(here, 'out');
if ~exist(outdir, 'dir'), mkdir(outdir); end
logfile = fullfile(outdir, 'range_analysis_results.txt');
if exist(logfile, 'file'), delete(logfile); end
diary(logfile);

%% Datasets (confirmed in docs/Project6_Implementation_Plan.md section 4.2)
ds(1).name  = 'Dataset 1: official fraction sample';
ds(1).A     = [0.1 0.1 0.4 0.3; 0.2 0.8 0.6 0.5; 0.9 0.1 0.3 0.2; 0.3 0.1 0.4 0.6];
ds(1).b     = [0.2; 0.1; 0.8; 0.4];
ds(1).xtrue = [];

A2 = [1 1 4 3; 2 7 6 5; 9 10 3 11; 16 1 14 13];
b2 = [2; 10; 8; 4];
ds(2).name  = 'Dataset 2: Linear1.m integer system scaled by 1/4';
ds(2).A     = A2 / 4;
ds(2).b     = b2 / 4;
ds(2).xtrue = [];

ds(3).name  = 'Dataset 3: P5 mixed-sign matrix, b = A*x_true';
ds(3).A     = [ 2.00  0.50  0.25 -0.25;
                0.50  1.75 -0.50  0.25;
               -0.25  0.50  1.50  0.50;
                0.25 -0.50  0.75  1.75];
ds(3).xtrue = [0.5; -0.25; 0.75; -1.0];
ds(3).b     = ds(3).A * ds(3).xtrue;

fmt(1) = make_fmt(16, 4);   % chosen format
fmt(2) = make_fmt(16, 3);   % assignment's suggested format, for comparison

ident = @(v) v;
range_rows = {};
err_rows   = {};

for k = 1:numel(ds)
    A = ds(k).A;  b = ds(k).b;
    fprintf('\n==================== %s ====================\n', ds(k).name);

    % ---- MATLAB double reference
    x_ml = A \ b;
    [Qm, Rm] = qr(A);
    ref = solve_givens(A, b, ident);
    % Align MATLAB's sign convention with the Givens/CORDIC one (radius >= 0)
    D  = diag(sign_nz(diag(ref.R)) .* sign_nz(diag(Rm)));
    Qm = Qm * D;  Rm = D * Rm;

    fprintf('cond(A) = %.4f\n', cond(A));
    fprintf('x (MATLAB A\\b)      = [%s]\n', sprintf(' %9.6f', x_ml));
    fprintf('x (Givens double)   = [%s]\n', sprintf(' %9.6f', ref.x));
    if ~isempty(ds(k).xtrue)
        fprintf('x_true              = [%s]  max|x - x_true| = %.3e\n', ...
            sprintf(' %9.6f', ds(k).xtrue), max(abs(x_ml - ds(k).xtrue)));
    end
    fprintf('||A*x - b||_2 (MATLAB) = %.3e\n', norm(A * x_ml - b));
    fprintf('Givens vs MATLAB qr (sign-aligned): max|dQ| = %.3e, max|dR| = %.3e\n', ...
        max(abs(ref.QT.' - Qm), [], 'all'), max(abs(ref.R - Rm), [], 'all'));

    % ---- Range table from the double Givens run
    q = { 'A',                         A;
          'b',                         b;
          'Q^T',                       ref.QT;
          'R',                         ref.R;
          'mat-vec partial sums',      ref.partial;
          'y = Q^T b',                 ref.y;
          'back-sub y updates',        ref.bs;
          'x',                         ref.x };
    fprintf('\n%-24s %10s', 'quantity', 'max|v|');
    for f = fmt, fprintf(' %16s', f.name); end
    fprintf('\n');
    for r = 1:size(q, 1)
        v = q{r, 2};
        m = max(abs(v(:)));
        fprintf('%-24s %10.4f', q{r, 1}, m);
        row = {k, q{r, 1}, m};
        for f = fmt
            ok = all(v(:) <= f.hi & v(:) >= f.lo);
            fprintf(' %9s x%5.2f', pass_str(ok), f.hi / max(m, eps));
            row = [row, {pass_str(ok), f.hi / max(m, eps)}]; %#ok<AGROW>
        end
        fprintf('\n');
        range_rows(end + 1, :) = row; %#ok<SAGROW>
    end

    % ---- Fixed-point emulation in each format
    fprintf('\nFixed-point emulation (exact rotations, quantize every stored value):\n');
    fprintf('%-16s %12s %8s %12s %12s %6s\n', 'format', 'max|dx|', 'LSB', 'rel ||dx||', '||Ax-b||', 'sat');
    for f = fmt
        qf = @(v) quantize(v, f);
        fx = solve_givens(A, b, qf);
        dx   = fx.x - x_ml;
        nsat = sum(fx.log > f.hi | fx.log < f.lo);
        fprintf('%-16s %12.3e %8.2f %12.3e %12.3e %6d\n', f.name, max(abs(dx)), ...
            max(abs(dx)) / f.lsb, norm(dx) / norm(x_ml), norm(A * fx.x - b), nsat);
        err_rows(end + 1, :) = {k, f.name, max(abs(dx)), max(abs(dx)) / f.lsb, ...
            norm(dx) / norm(x_ml), norm(A * fx.x - b), nsat, ...
            max(abs(fx.QT - ref.QT), [], 'all'), max(abs(fx.R - ref.R), [], 'all')}; %#ok<SAGROW>
    end
    ds(k).x_ml = x_ml;
end

%% CSV outputs
write_csv(fullfile(outdir, 'range_table.csv'), ...
    {'dataset', 'quantity', 'max_abs', 'pass_16_4', 'headroom_16_4', 'pass_16_3', 'headroom_16_3'}, range_rows);
write_csv(fullfile(outdir, 'error_table.csv'), ...
    {'dataset', 'format', 'max_abs_dx', 'max_abs_dx_lsb', 'rel_norm_dx', 'residual', ...
     'saturations', 'max_abs_dQT', 'max_abs_dR'}, err_rows);

%% Header for ARM / HLS testbenches
write_header(fullfile(outdir, 'datasets.h'), ds, fmt(1));

fprintf('\nWrote: %s\n', outdir);
diary off;

%% ======================= local functions =======================

function f = make_fmt(W, I)
    f.name = sprintf('ap_fixed<%d,%d>', W, I);
    f.W = W;  f.I = I;  f.F = W - I;
    f.lsb = 2^-(W - I);
    f.hi  = 2^(I - 1) - f.lsb;
    f.lo  = -2^(I - 1);
end

function v = quantize(v, f)
    % AP_RND (round half toward +inf) then AP_SAT
    v = floor(v / f.lsb + 0.5) * f.lsb;
    v = min(max(v, f.lo), f.hi);
end

function s = sign_nz(v)
    s = sign(v);  s(s == 0) = 1;
end

function s = pass_str(ok)
    if ok, s = 'PASS'; else, s = 'FAIL'; end
end

function [v, log] = qq(v, q, log)
    % Record the pre-quantization value (for saturation counting), then quantize.
    log = [log; v(:)];
    v = q(v);
end

function out = solve_givens(A, b, q)
    % Givens QR in the Project 5 ATSA order, then y = Q^T b, then
    % column-oriented back-substitution (Iterative_Back_substitution_function.txt).
    n = 4;  log = [];
    [A, log] = qq(A, q, log);
    [b, log] = qq(b, q, log);
    R = A;  T = eye(n);              % T accumulates Q^T (P5 internal T)
    % [upper lower pivot_col], 1-based: col 1 pairs (3,4),(2,3),(1,2); col 2 (3,4),(2,3); col 3 (3,4)
    order = [3 4 1; 2 3 1; 1 2 1; 3 4 2; 2 3 2; 3 4 3];
    for e = 1:size(order, 1)
        u = order(e, 1);  l = order(e, 2);  p = order(e, 3);
        r = hypot(R(u, p), R(l, p));
        if r == 0, c = 1; s = 0; else, c = R(u, p) / r; s = R(l, p) / r; end
        ru =  c * R(u, :) + s * R(l, :);
        rl = -s * R(u, :) + c * R(l, :);
        ru(p) = r;  rl(p) = 0;           % vectoring output: radius >= 0, residual 0
        [R(u, :), log] = qq(ru, q, log);
        [R(l, :), log] = qq(rl, q, log);
        tu =  c * T(u, :) + s * T(l, :);
        tl = -s * T(u, :) + c * T(l, :);
        [T(u, :), log] = qq(tu, q, log);
        [T(l, :), log] = qq(tl, q, log);
    end
    QT = T;
    % Mat-vec with a wide accumulator; only the output is quantized.
    partial = cumsum(QT .* b.', 2);
    [y, log] = qq(partial(:, end), q, log);
    % Column-oriented back-substitution.
    x = zeros(n, 1);  yw = y;  bs = [];
    for j = n:-1:1
        if R(j, j) == 0, error('Matrix is singular!'); end
        [x(j), log] = qq(yw(j) / R(j, j), q, log);
        if j > 1
            [yw(1:j-1), log] = qq(yw(1:j-1) - R(1:j-1, j) * x(j), q, log);
            bs = [bs; yw(1:j-1)]; %#ok<AGROW>
        end
    end
    out = struct('QT', QT, 'R', R, 'partial', partial, 'y', y, ...
                 'bs', bs, 'x', x, 'log', log);
end

function write_csv(path, header, rows)
    fid = fopen(path, 'w');
    fprintf(fid, '%s\n', strjoin(header, ','));
    for r = 1:size(rows, 1)
        cells = cell(1, size(rows, 2));
        for c = 1:size(rows, 2)
            v = rows{r, c};
            if ischar(v), cells{c} = v; else, cells{c} = sprintf('%.6g', v); end
        end
        fprintf(fid, '%s\n', strjoin(cells, ','));
    end
    fclose(fid);
end

function write_header(path, ds, f)
    n = numel(ds);
    fid = fopen(path, 'w');
    fprintf(fid, '// Auto-generated by src/matlab/range_analysis.m. Do not edit by hand.\n');
    fprintf(fid, '// Role  : the 3 datasets (A, b), MATLAB reference x, and <16,4> raw bits.\n');
    fprintf(fid, '// Origin: NEW (generated). Copies: src/matlab/out/, src/arm_Vitis/, src/fpga_hls/\n');
    fprintf(fid, '// Raw values are %s bit patterns (AP_RND, AP_SAT), %d fraction bits.\n', f.name, f.F);
    fprintf(fid, '#ifndef PROJECT6_DATASETS_H\n#define PROJECT6_DATASETS_H\n\n#include <stdint.h>\n\n');
    fprintf(fid, '#define P6_NUM_DATASETS %d\n#define P6_N 4\n#define P6_FRAC_BITS %d\n\n', n, f.F);
    fprintf(fid, 'static const char* const kDatasetName[P6_NUM_DATASETS] = {\n');
    for k = 1:n, fprintf(fid, '    "%s",\n', ds(k).name); end
    fprintf(fid, '};\n\n');

    fprintf(fid, 'static const double kA[P6_NUM_DATASETS][P6_N][P6_N] = {\n');
    for k = 1:n, fprintf(fid, '    %s,\n', mat_str(ds(k).A, '%.17g')); end
    fprintf(fid, '};\n\n');
    fprintf(fid, 'static const double kB[P6_NUM_DATASETS][P6_N] = {\n');
    for k = 1:n, fprintf(fid, '    %s,\n', vec_str(ds(k).b, '%.17g')); end
    fprintf(fid, '};\n\n');

    fprintf(fid, 'static const int16_t kA_raw[P6_NUM_DATASETS][P6_N][P6_N] = {\n');
    for k = 1:n, fprintf(fid, '    %s,\n', mat_str(round(quantize(ds(k).A, f) / f.lsb), '%d')); end
    fprintf(fid, '};\n\n');
    fprintf(fid, 'static const int16_t kB_raw[P6_NUM_DATASETS][P6_N] = {\n');
    for k = 1:n, fprintf(fid, '    %s,\n', vec_str(round(quantize(ds(k).b, f) / f.lsb), '%d')); end
    fprintf(fid, '};\n\n');

    fprintf(fid, '// MATLAB double reference solution (A\\b)\n');
    fprintf(fid, 'static const double kXref[P6_NUM_DATASETS][P6_N] = {\n');
    for k = 1:n, fprintf(fid, '    %s,\n', vec_str(ds(k).x_ml, '%.17g')); end
    fprintf(fid, '};\n\n#endif // PROJECT6_DATASETS_H\n');
    fclose(fid);
end

function s = vec_str(v, spec)
    s = ['{', strjoin(arrayfun(@(e) sprintf(spec, e), v(:).', 'UniformOutput', false), ', '), '}'];
end

function s = mat_str(M, spec)
    rows = arrayfun(@(r) vec_str(M(r, :), spec), 1:size(M, 1), 'UniformOutput', false);
    s = ['{', strjoin(rows, ', '), '}'];
end
