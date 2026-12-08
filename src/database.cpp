#include "vecto_core/database.hpp"
#include<stdexcept>

namespace vecto_core {
    void Database::insert(int id, const std::vector<float>& vec){
        if(vec.size() != dim){
            throw std::invalid_argument("Vector dimension does not match");
        }
        else{
            records_.push_back({id,vec});
        }
    }

    size_t Database::size() const{
        return records_.size();
    }

    float Database::l2_distance_squared(const std::vector<float>& a, const std::vector<float>& b){
        if(a.size() != b.size()){
            throw std::invalid_argument("size does not match");
        }
        float sum = 0.0f;
        for (size_t i = 0; i < a.size(); i++)
        {
            float diff = a[i] - b[i];
            sum += diff*diff;
        }
        return sum;
    }
}