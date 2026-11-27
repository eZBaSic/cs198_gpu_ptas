#pragma once
#include <vector>
#include <cstdint>

namespace motif::iter{
    class CombinationsWithReplacement{
        public:
            CombinationsWithReplacement() = default;
            CombinationsWithReplacement(int32_t n, int32_t r){ // n and r here are different
                _size = r;
                _max_value = n - 1;
                combination = std::vector<int32_t>(r, 0);
            }

            int32_t size(){ return _size; } 
            bool has_next(){ return _has_next; } 

            std::vector<int32_t> next(){
                std::vector<int32_t> _combination = combination;
                if (_has_next) try_update_next();
                return _combination;
            }

        private:
            int32_t _size, _max_value;
            bool _has_next = true;
            std::vector<int32_t> combination;

            void try_update_next(){
                int32_t j = -1;
                for (int32_t i = _size - 1; i >= 0; i--){
                    if (combination[i] < _max_value){
                        j = i;
                        break;
                    }
                } if (j == -1){ // not ok
                    _has_next = false;
                    return;
                }

                combination[j]++;
                for (int32_t i = j + 1; i < _size; i++){
                    combination[i] = combination[j];
                }
            }
    };
}   

