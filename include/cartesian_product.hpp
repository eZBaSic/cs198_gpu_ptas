#pragma once
#include <vector>
#include <cstdint>

namespace motif::iter{
    class CartesianProduct{
        public:
            CartesianProduct() = default;
            CartesianProduct(std::vector<int32_t> &v){
                _size = std::size(v);
                sizes = std::vector<int32_t>(v);
                cartesian_product = std::vector<int32_t>(_size, 0);
            }

            int32_t size(){ return _size; } 
            bool has_next(){ return _has_next; } 

            std::vector<int32_t> next(){
                std::vector<int32_t> _cartesian_product = cartesian_product;
                if (_has_next) try_update_next();
                return _cartesian_product;
            }

        private:
            int32_t _size;
            bool _has_next = true;
            std::vector<int32_t> sizes, cartesian_product;

            void try_update_next(){
                cartesian_product[_size - 1]++;
                int32_t carry = 0;
                for (int i = _size - 1; i >= 0; i--){
                    if (carry == 1){
                        cartesian_product[i]++;
                        carry = 0;
                    } if (cartesian_product[i] == sizes[i]){
                        cartesian_product[i] = 0;
                        carry = 1;
                    }
                } if (carry == 1) _has_next = false;
            }
    };
}   

