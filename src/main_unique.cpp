#include <iostream>
#include <cstdint>
#include <vector>
#include <string>
#include <set>

#include "substring_subsetter.hpp"
#include "consensus_string.hpp"

extern void get_input(int32_t &, char**, int32_t &, int32_t &, int32_t &, int32_t &, int32_t &, std::vector<char> &, std::vector<std::string> &);
extern void validate_input(int32_t &, int32_t &, int32_t &, int32_t &, std::vector<char> &, std::vector<std::string> &);
extern std::vector<std::string> get_closest_substrings(std::vector<std::string> &, motif::ConsensusString &, int32_t &, int32_t &);

int main(int32_t argc, char** argv){
    int32_t a, k, n, l, r; // n is unused
    std::vector<char> Z;
    std::vector<std::string> S;
    get_input(argc, argv, a, k, n, l, r, Z, S);
    validate_input(a, k, l, r, Z, S);

    motif::ConsensusString s; 
    motif::SubstringSubsetter gen(S, r, l);
    std::set<std::string> m;
    do { // 1.
        std::vector<std::string> r_subset = gen.next();
        motif::ConsensusString guess_median(r_subset, r, l, Z, a); // 1.a.
        if (m.contains(guess_median.motif())) continue;
        m.insert(guess_median.motif());
        std::vector<std::string> t = get_closest_substrings(S, guess_median, k, l); // 1.b.
        motif::ConsensusString approximate_median(t, k, l, Z, a); // 1.c. & 1.d.
        if (approximate_median.cost() < s.cost()) s = approximate_median;
    } while(gen.has_next());

    std::cout << "Min cost: " << s.cost() << '\n';
    std::cout << "Motif: " << s.motif() << '\n';
    for (std::string &ti : s.substrings()){
        std::cout << ti << '\n';
    }
}
