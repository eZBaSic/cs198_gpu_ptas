#include <iostream>
#include <cstdint>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <tuple>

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

    motif::SubstringSubsetter gen(S, r, l);
    std::map<std::string, motif::ConsensusString> m;
    do { // 1.
        std::vector<std::string> r_subset = gen.next();
        motif::ConsensusString guess_median(r_subset, r, l, Z, a); // 1.a.
        if (m.contains(guess_median.motif())) continue;
        std::vector<std::string> t = get_closest_substrings(S, guess_median, k, l); // 1.b.
        motif::ConsensusString approximate_median(t, k, l, Z, a); // 1.c. & 1.d.
        m[guess_median.motif()] = approximate_median;
    } while(gen.has_next());

    std::set<std::tuple<int32_t, motif::ConsensusString>> output;
    for (const auto & [_, approximate_median] : m){
        output.insert(std::make_tuple(approximate_median.cost(), approximate_median));
    }

    int32_t min_cost = std::get<0>(*begin(output));
    std::cout << "Min cost: " << min_cost << '\n';
    for (const auto & [s_cost, s]: output){
        if (s_cost > min_cost) break;
        std::cout << "Motif: " << s.motif() << '\n';
        for (std::string &ti : s.substrings()){
            std::cout << ti << '\n';
        } std::cout << '\n';
    }
}
