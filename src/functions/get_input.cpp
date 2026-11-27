#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstdlib>

void get_input(int32_t &argc, char** argv, int32_t &a, int32_t &k, int32_t &n, int32_t &l, int32_t &r, std::vector<char> &Z, std::vector<std::string> &S){
    std::cin >> a >> k >> n >> l;

    Z = std::vector<char>(a, '_');
    for (int32_t i = 0; i < a; i++){
        std::cin >> Z[i];
    } 
        
    S = std::vector<std::string>(k, "_");
    for (int32_t i = 0; i < k; i++) {
        std::cin >> S[i];
    }

    if (argc < 2){
        std::cout << "ERROR: Missing argument for r\n";
        exit(EXIT_FAILURE);
    } else if (argc > 2){
        std::cout << "ERROR: Too many arguments\n";
        exit(EXIT_FAILURE);
    }
    
    r = std::stoi(argv[1]);
}
