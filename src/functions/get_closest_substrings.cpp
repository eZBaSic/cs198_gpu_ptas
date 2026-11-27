#include <vector>
#include <string>
#include <cstdint>
#include <climits>

#include "consensus_string.hpp"

int32_t get_cost(std::string &s_motif, std::string &tj, int32_t l){
    int32_t cost = 0;
    for (int32_t i = 0; i < l; i++){
        if (s_motif[i] != tj[i]) cost++;
    } return cost;
}

std::vector<std::string> get_closest_substrings(std::vector<std::string> &S, motif::ConsensusString &s, int32_t &k, int32_t &l){
    std::string s_motif = s.motif();
    std::vector<std::string> t;
    for (int32_t i = 0; i < k; i++){
        std::string ti;
        int32_t best_cost = INT_MAX;
        for (int32_t j = 0; j < std::size(S[i]) - l + 1; j++){
            std::string tj = S[i].substr(j, l);
            int32_t cost_tj = get_cost(s_motif, tj, l);
            if (cost_tj < best_cost){
                ti = tj;
                best_cost = cost_tj;
            } 
        } t.push_back(ti);
    } return t;
}