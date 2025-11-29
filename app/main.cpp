#include <cstddef>
#include <iostream>
#include "fft.hpp"


int main(){
    std::cout<< "fft test" << std::endl;
    const vecc data = {1.0, 1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0};
    vecc copy_1 = data;
    vecc copy_2 = data;
    
    rec_fft(copy_1);
    const size_t length_n = copy_2.size();
    bit_reversal(copy_2,length_n);
    iter_fft(copy_2, length_n);
    
    std::cout << "recursive\n";
    for (const auto& val: copy_1){
        std::cout << val << "\n";
    }
    std::cout << "iteritive\n";
    for (const auto& val :copy_2){
        std::cout << val << "\n";
    }

    return 0;
}
