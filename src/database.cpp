#include "vecto_core/database.hpp"
#include<stdexcept>
#include<queue>
#include<algorithm>
using namespace std;

namespace vecto_core {
    void Database::insert(int id, const vector<float>& vec){
        if(vec.size() != dim){
            throw invalid_argument("Vector dimension does not match");
        }
        else{
            records_.push_back({id,vec});
        }
    }

    size_t Database::size() const{
        return records_.size();
    }

    float Database::l2_distance_squared(const vector<float>& a, const vector<float>& b){
        if(a.size() != b.size()){
            throw invalid_argument("size does not match");
        }
        float sum = 0.0f;
        for (size_t i = 0; i < a.size(); i++)
        {
            float diff = a[i] - b[i];
            sum += diff*diff;
        }
        return sum;
    }

    vector<SearchResult> Database::search(const vector<float> &vec, size_t k) const{
        if(vec.size() != dim){
            throw invalid_argument("size does not match");
        }
        if(k==0 || records_.empty()) return {};

        priority_queue<pair<float, int>> max_heap;
        for (size_t i = 0; i < records_.size(); i++)
        {
            float dist = l2_distance_squared(vec, records_[i].data);
            max_heap.push({dist, records_[i].id});

            if (max_heap.size() > k)
            {
                max_heap.pop();
            }
            
        }
        vector<SearchResult> s;
        while (!max_heap.empty())
        {
            auto top = max_heap.top();
            s.push_back({top.second, top.first});
            max_heap.pop();
        }
        reverse(s.begin(), s.end());
        return s;
    }
}