#pragma once
#include <vector>
#include <string>
#include <cstdint>

#include "combinations_with_replacement.hpp"
#include "cartesian_product.hpp"

namespace motif{
    class SubstringSubsetter{
        public:
            SubstringSubsetter() = default;
            SubstringSubsetter(std::vector<std::string> &S,  int32_t r, int32_t l){
                _r = r;
                _l = l;
                _size = std::size(S);
                _strings = S;
                comb_gen = motif::iter::CombinationsWithReplacement(_size, _r);
                combination = comb_gen.next();
                set_cartesian_product();
                set_substrings();
            }

            int32_t size(){ return _size; } 
            bool has_next(){ return _has_next; } 

            std::vector<std::string> next(){
                std::vector<std::string> _substrings = substrings;
                if (_has_next) try_update_next();
                return _substrings;
            }

        private:
            int32_t _size, _r, _l;
            std::vector<std::string> _strings, substrings;
            motif::iter::CombinationsWithReplacement comb_gen;
            motif::iter::CartesianProduct prod_gen;
            std::vector<int32_t> combination, uniq_combination, uniq_sizes, cartesian_product;
            bool _has_uniq_combination = false, _has_next = true;

            void set_unique_combination(){
                uniq_combination = std::vector<int32_t>();
                int32_t p = combination[0] - 1;
                for (int32_t i = 0; i < _r; i++){
                    if (combination[i] == p) continue;
                    uniq_combination.push_back(combination[i]);
                    p = combination[i];
                } 
            }

            void set_unique_sizes(){
                uniq_sizes = std::vector<int32_t>();
                for (int32_t i = 0; i < std::size(uniq_combination); i++){
                    int32_t j = uniq_combination[i];
                    uniq_sizes.push_back(std::size(_strings[j]) - _l + 1);
                } 
            }

            void set_cartesian_product(){
                if (!_has_uniq_combination){
                    set_unique_combination();
                    set_unique_sizes();
                    prod_gen = motif::iter::CartesianProduct(uniq_sizes);
                    _has_uniq_combination = true;
                } cartesian_product = prod_gen.next();
            }

            void set_substrings(){
                substrings = std::vector<std::string>();
                int32_t p = uniq_combination[0], start_ix = cartesian_product[0];
                std::string _string = _strings[p];
                for (int32_t i = 0, j = 0; i < _r && j < std::size(uniq_combination); ){
                    if (combination[i] != p){
                        j++;
                        p = uniq_combination[j];
                        _string = _strings[p];
                        start_ix = cartesian_product[j];
                        continue; 
                    } substrings.push_back(_string.substr(start_ix, _l));
                    i++;
                }
            }

            void try_update_next(){
                if (prod_gen.has_next()){
                    set_cartesian_product();
                    set_substrings();
                } else if (comb_gen.has_next()){
                    _has_uniq_combination = false;
                    combination = comb_gen.next();
                    set_cartesian_product();
                    set_substrings();
                } else _has_next = false;
            }
    };
}   

