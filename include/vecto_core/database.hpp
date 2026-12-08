#pragma once
#include<vector>
#include<cstddef>

namespace vecto_core {

    struct VectorRecord
    {
        int id;
        std::vector<float> data;
    };

    struct SearchResult{
        int id;
        float distance;
    };
        
    class Database {
        private:
            size_t dim;
            std::vector<VectorRecord> records_;
        public:
            // explicit will prevent unwanted type conversions
            explicit Database(size_t d) : dim(d) {}
            void insert(int id, const std::vector<float> &vec);
            size_t size() const;
            static float l2_distance_squared(const std::vector<float>& a, const std::vector<float>& b);
            std::vector<SearchResult> search(const std::vector<float> &vec, size_t k) const;
    };


}