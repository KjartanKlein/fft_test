#include <vector>
#include <cmath>
#include <complex>
#include <numbers>
using vecc = std::vector<std::complex<double>>;
void rec_fft(vecc &input){
    const size_t size = input.size();
    if(size <= 1 ) [[unlikely]]{
        return;
    }
    const size_t half = size/2;
    const double twiddle = -std::numbers::pi/((double)half);
    
    vecc even(half);
    vecc odd(half);
    
    for (size_t i = 0; i < half; ++i) {
        even[i] = input[2 * i];
        odd[i] = input[2 * i + 1];
    }

    rec_fft(even);
    rec_fft(odd);

    for(size_t i = 0; i < half; ++i){
        const std::complex<double> val_t = std::polar(1.0, i*twiddle) * odd[i]; 
        input[i] = even[i] + val_t;
        input[i + half] =even[i] - val_t;
    }
}

inline void bit_reversal(vecc &vec, const size_t length_n){
    size_t log2n = 0;
    while ((1u << log2n) < length_n){
        log2n++;
    }
    for(size_t i = 1; i<length_n; i++){
        size_t j = 0;        
        for (size_t k = 0; k < log2n; k++) {
            j = (j << 1) | ((i >> k) & 1);
        }
        if (i < j){
            std::swap(vec[i],vec[j]);
        }
    }
}
void iter_fft(vecc &vecc_a, size_t length_n){
    for(size_t block_size=1; block_size < length_n; block_size<<=1){ // 2 4 8 ...-> n/2
        for(size_t chunk = 0; chunk < length_n; chunk +=2*block_size){ // 0 4 16 ... -> n
            for (size_t i = 0; i< block_size; i++){ // 0 1 2 ...-> block_size
                const size_t step = chunk + i;
                const size_t step_rev = step + block_size;
                const std::complex<double> com_t = std::polar(1.0, -std::numbers::pi * i/block_size ) *vecc_a[step_rev];
                const auto com_u = vecc_a[step];
                vecc_a[step] = com_u + com_t; 
                vecc_a[step_rev] = com_u-com_t;
            }
        }
    }

}