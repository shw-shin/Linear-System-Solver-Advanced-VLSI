%% qrd_verify_offline.m
% Offline comparison of saved AUP-ZU3 UART results with MATLAB QR.
% Place board_result.txt in the same folder as this script, then run this file.

clear; clc; close all;

%% ---------------- Configuration ----------------
scriptDir = fileparts(mfilename('fullpath'));
logfile = fullfile(scriptDir, 'board_result.txt');
FRAC    = 12;              % Q4.12 (main.cpp: QRD_FRAC_BITS = 12)
LSB     = 2^(-FRAC);       % 1 LSB = 2.44e-4

% Pass limits used by main.cpp
limQR    = 5.0e-3;
limOrth  = 5.0e-3;
limLower = 2.0e-3;

% Original double inputs sent by main.cpp, in the same order as the log blocks.
ref(1).name = 'Project 5 sample matrix';
ref(1).A = [0.6900 0.5054 0.5914 0.5547;
            0.3784 0.2577 0.2073 0.6262;
            0.3401 0.8438 0.0687 0.4099;
            0.8799 0.3194 0.9805 0.0850];

ref(2).name = 'additional mixed-sign matrix';
ref(2).A = [ 2.00  0.50  0.25 -0.25;
             0.50  1.75 -0.50  0.25;
            -0.25  0.50  1.50  0.50;
             0.25 -0.50  0.75  1.75];

%% ---------------- Read saved board log ----------------
if ~isfile(logfile)
    error('Cannot find %s. Place the saved board serial log beside this script.', logfile);
end
tests = parse_uart_log(logfile);
if isempty(tests)
    error('No test blocks in the expected ===== name ===== format were found in the log.');
end

diary(fullfile(scriptDir, 'qrd_verify_results.txt')); diary on;
fprintf('QRD verification (Q4.12, 1 LSB = %.3e)\n', LSB);
fprintf('Found %d test matrices.\n\n', numel(tests));

summary = zeros(numel(tests), 8);

for t = 1:numel(tests)
    T = tests(t);
    if isempty(T.A) || isempty(T.Q) || isempty(T.R)
        fprintf('[%s] Skipped: A, Q, or R could not be read (for example, due to a timeout).\n\n', T.name);
        summary(t,:) = NaN;
        continue
    end

    % The UART log prints four decimal places. Rounding the printed values to Q4.12
    % recovers the transmitted fixed-point values because the print resolution is
    % finer than half an LSB.
    Aq = round(T.A * 2^FRAC) / 2^FRAC;
    Qh = round(T.Q * 2^FRAC) / 2^FRAC;
    Rh = round(T.R * 2^FRAC) / 2^FRAC;

    % Original double input, matched by test order; used to report input quantization error.
    if t <= numel(ref), Ad = ref(t).A; else, Ad = Aq; end

    fprintf('===== %s =====\n', T.name);
    fprintf('cond(A_q) = %.3f\n', cond(Aq));
    fprintf('Input quantization max|A_q - A| = %.3e (%.2f LSB)\n', ...
            max(abs(Aq(:)-Ad(:))), max(abs(Aq(:)-Ad(:)))/LSB);

    %% (1) Q*R = A
    E_q  = Qh*Rh - Aq;     % Quantized board input reference (algorithm/fixed-point error)
    E_d  = Qh*Rh - Ad;     % Original double input reference (includes input quantization error)
    relF = norm(E_q,'fro') / norm(Aq,'fro');

    %% (2) Orthogonality
    E_o = Qh'*Qh - eye(4);

    %% (3) Lower-triangular part of R
    E_l = tril(Rh, -1);

    %% (4) MATLAB reference: use the same Q4.12-quantized input as the board.
    %     Normalize diagonal signs before comparing QR factors.
    [Qm, Rm] = qr(Aq);
    [Qm, Rm] = fix_sign(Qm, Rm);

    % Normalize the board result the same way; Q*R is unchanged.
    negdiag = any(diag(Rh) < 0);
    [Qh_n, Rh_n] = fix_sign(Qh, Rh);

    dQ = Qh_n - Qm;
    dR = Rh_n - triu(Rm);  % The lower-triangular part is evaluated separately.

    fprintf('\n  [Q*R = A]\n');
    fprintf('    max|QR - A_q|  = %.3e (%.2f LSB)   <- algorithm/fixed-point error\n', max(abs(E_q(:))), max(abs(E_q(:)))/LSB);
    fprintf('    max|QR - A|    = %.3e (%.2f LSB)   <- includes input quantization\n',        max(abs(E_d(:))), max(abs(E_d(:)))/LSB);
    fprintf('    ||QR-A_q||_F / ||A_q||_F = %.3e\n', relF);
    fprintf('  [Q''Q = I]  max abs error = %.3e (%.2f LSB)\n', max(abs(E_o(:))), max(abs(E_o(:)))/LSB);
    fprintf('  [Lower triangle of R] max|R(i>j)| = %.3e (%.2f LSB)\n', max(abs(E_l(:))), max(abs(E_l(:)))/LSB);
    fprintf('  [Compared with MATLAB qr()]\n');
    fprintf('    max|Q_hw - Q_ref| = %.3e (%.2f LSB)\n', max(abs(dQ(:))), max(abs(dQ(:)))/LSB);
    fprintf('    max|R_hw - R_ref| = %.3e (%.2f LSB)  (upper-triangular part)\n', max(abs(dR(:))), max(abs(dR(:)))/LSB);
    if negdiag
        fprintf('    Note: a negative diagonal entry in board R was sign-normalized before comparison.\n');
    end

    pass = [max(abs(E_q(:))) <= limQR, max(abs(E_o(:))) <= limOrth, max(abs(E_l(:))) <= limLower];
    fprintf('  Pass/fail (main.cpp limits): QR %s, orthogonality %s, lower triangle %s\n\n', ...
            pf(pass(1)), pf(pass(2)), pf(pass(3)));

    summary(t,:) = [max(abs(E_q(:))), max(abs(E_d(:))), relF, max(abs(E_o(:))), ...
                    max(abs(E_l(:))), max(abs(dQ(:))), max(abs(dR(:))), cond(Aq)];

    %% Error visualization in LSBs
    figure('Name', T.name, 'Position', [100 100 1000 300]);
    subplot(1,3,1); imagesc(abs(E_q)/LSB); colorbar; axis image;
    title('|Q*R - A_q| [LSB]'); set(gca,'XTick',1:4,'YTick',1:4);
    subplot(1,3,2); imagesc(abs(dQ)/LSB);  colorbar; axis image;
    title('|Q_{hw} - Q_{MATLAB}| [LSB]'); set(gca,'XTick',1:4,'YTick',1:4);
    subplot(1,3,3); imagesc(abs(dR)/LSB);  colorbar; axis image;
    title('|R_{hw} - R_{MATLAB}| [LSB]'); set(gca,'XTick',1:4,'YTick',1:4);
    if exist('sgtitle','file'), sgtitle(T.name); end
    saveas(gcf, fullfile(scriptDir, sprintf('qrd_error_test%d.png', t)));
end

%% ---------------- Summary table ----------------
fprintf('===== Summary (absolute errors) =====\n');
fprintf('%-34s %10s %10s %10s %10s %10s %10s %10s\n', ...
    'test', 'QR-A_q', 'QR-A', 'rel(F)', 'Q''Q-I', 'tril(R)', 'Q vs ref', 'R vs ref');
for t = 1:numel(tests)
    if any(isnan(summary(t,:))), continue, end
    fprintf('%-34s %10.2e %10.2e %10.2e %10.2e %10.2e %10.2e %10.2e\n', ...
        tests(t).name, summary(t,1:7));
end
diary off;
fprintf('\nResults saved beside this script: qrd_verify_results.txt and qrd_error_test*.png\n');

%% ====================== local functions ======================
function tests = parse_uart_log(fname)
% Expected main.cpp log format:
%   ===== <name> =====
%   A (Q4.12):      followed by four matrix rows
%   Q:              followed by four matrix rows
%   R:              followed by four matrix rows
    lines = regexp(fileread(fname), '\r?\n', 'split');
    tests = struct('name', {}, 'A', {}, 'Q', {}, 'R', {});
    cur = 0; i = 1;
    while i <= numel(lines)
        ln  = strtrim(lines{i});
        tok = regexp(ln, '^=+\s*(.*?)\s*=+$', 'tokens', 'once');
        if ~isempty(tok)
            cur = cur + 1;
            tests(cur).name = tok{1};
            tests(cur).A = []; tests(cur).Q = []; tests(cur).R = [];
        elseif cur > 0
            fld = '';
            if     startsWith(ln, 'A (Q4.12)'), fld = 'A';
            elseif strcmp(ln, 'Q:'),            fld = 'Q';
            elseif strcmp(ln, 'R:'),            fld = 'R';
            end
            if ~isempty(fld) && i + 4 <= numel(lines)
                M = zeros(4);
                ok = true;
                for r = 1:4
                    v = sscanf(lines{i + r}, '%f', [1 4]);
                    if numel(v) ~= 4, ok = false; break, end
                    M(r,:) = v;
                end
                if ok
                    tests(cur).(fld) = M;
                    i = i + 4;
                end
            end
        end
        i = i + 1;
    end
end

function [Q, R] = fix_sign(Q, R)
% Make the diagonal of R nonnegative without changing Q*R.
    d = sign(diag(R)); d(d == 0) = 1;
    D = diag(d);
    Q = Q * D;
    R = D * R;
end

function s = pf(tf)
    if tf, s = 'PASS'; else, s = 'FAIL'; end
end
