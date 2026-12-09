# DSP ENGINE

## PROCEDURE
Encode ASCII text or a small black-and-white icon into bits
Map them to QPSK (start simple with 2 bits/symbol) and 16-QAM (4 bits/symbol)
Load them onto FFT frequency bins, and run an IFFT
bonus: Write your own iterative Cooley-Tukey FFT/IFFT from scratch in C++ (using std::complex) and benchmark its latency against standard libraries.
