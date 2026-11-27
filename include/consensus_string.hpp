#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <climits>

namespace motif{
    class ConsensusString{
        public:
            ConsensusString() = default;
            ConsensusString(std::vector<std::string> &S, int32_t k, int32_t l, std::vector<char> &Z, int32_t a){
                _k = k;
                _l = l;
                _a = a;
                _Z = Z;
                _substrings = S;
                set_consensus();
            }

            bool operator<(const ConsensusString &other) const { return (_motif < other.motif()); }
            std::string motif() const { return _motif; }
            int32_t cost() const { return _cost; }
            std::vector<std::string> substrings() const { return _substrings; }

        private:
            std::vector<char> _Z;
            std::vector<std::string> _substrings;
            std::string _motif;
            int32_t _k, _l, _a, _cost = INT_MAX;

            int32_t get_index(char &c){
                for (int i = 0; i < _a; i++){
                    if (c == _Z[i]) return i;
                } return -1;
            }

            int32_t get_char(std::vector<int32_t> &cnt){
                int j = -1, cnt_j = -1;
                for (int i = 0; i < _a; i++){
                    if (cnt[i] > cnt_j){
                        cnt_j = cnt[i];
                        j = i;
                    }
                } return _Z[j];
            }
            
            void set_consensus(){
                _cost = 0;
                _motif.resize(_l);
                for (int32_t i = 0; i < _l; i++){
                    std::vector<int32_t> cnt(_a, 0);
                    for (int32_t j = 0; j < _k; j++){
                        int k = get_index(_substrings[j][i]);
                        cnt[k]++;
                    } _motif[i] = get_char(cnt);
                    _cost += _k - cnt[get_index(_motif[i])];
                }
            }
    };
}