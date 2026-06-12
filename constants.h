#pragma once
#include <complex>
#include <vector>

static constexpr int window_size = 512;
static constexpr double Fs = 1000.0; // Discret Freq

using ComplexD_t = std::complex<double>;
using ComplexVector_t = std::vector<ComplexD_t>;

// Recursive FFT ("Butterfly")
void calcFFT(ComplexVector_t& sig){
  size_t N = sig.size();
  if(N <= 1) return;

  ComplexVector_t even(N/2);
  ComplexVector_t odd(N/2);
  for(size_t i = 0; i < N/2; ++i){
    even[i] = sig[2*i];
    odd[i]  = sig[2*i + 1];
  }

  calcFFT(even);
  calcFFT(odd);

  for(size_t k = 0; k < N/2; ++k){
    // NOTE: e^(-i * 2*pi * k/N)
    ComplexD_t t = std::polar(1.0, -2.0 * M_PI * k / N) * odd[k];
    sig[k] = even[k] + t;
    sig[k + N/2] = even[k] - t;
  }
}
