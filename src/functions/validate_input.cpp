#include <iostream>
#include <cstdint>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>

bool is_valid(std::string &Si, std::vector<char> &Z, int32_t &l){
    if (size(Si) < l) return false;
    for (char &Sij : Si){
        if(std::find(begin(Z), end(Z), Sij) == end(Z)) return false;
    } return true;
}

void validate_input(int32_t &a, int32_t &k, int32_t &l, int32_t &r, std::vector<char> &Z, std::vector<std::string> &S){
    for (int32_t i = 0; i < k; i++) {
        if (!is_valid(S[i], Z, l)){
            std::cout << "ERROR: Invalid string for S[" << i + 1 << "]\n";
            exit(EXIT_FAILURE);
        }
    }

    if (r > k){
        std::cout << "ERROR: Value for r greater than value for k\n";
        exit(EXIT_FAILURE);
    }
}

