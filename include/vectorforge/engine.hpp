#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "distance.hpp"
#include "index.hpp"
#include "wal.hpp"

class VectorEngine {
public:
    VectorEngine(std::size_t dimension, std::unique_ptr<VectorIndex> index, std::unique_ptr<Distance> distance, const std::string& logPath);
    void insert(const std::string& id, const std::vector<double>& values);
    bool remove(const std::string& id);
    std::vector<SearchResult> search(const std::vector<double>& query, std::size_t k) const;
    void recover();
    std::size_t size() const;
    std::size_t dimension() const;

private:
    void checkDimension(const std::vector<double>& v) const;
    std::size_t dimension_;
    std::unique_ptr<VectorIndex> index_;
    std::unique_ptr<Distance> distance_;
    WriteAheadLog wal_;
};