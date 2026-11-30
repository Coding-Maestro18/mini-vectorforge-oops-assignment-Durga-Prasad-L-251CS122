#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>
#include "vectorforge/engine.hpp"
using namespace  std;

VectorEngine::VectorEngine(size_t dimension, unique_ptr<VectorIndex> index, unique_ptr<Distance> distance, const string& logPath)
    : dimension_(dimension), index_(std::move(index)), distance_(std::move(distance)), wal_(logPath) {
    if (dimension_ == 0) throw invalid_argument("VectorEngine dimension == 0 not allowed");
    else if (!index_) throw invalid_argument("Invalid index");
    else if (!distance_) throw invalid_argument("Invalid distance");
}

void VectorEngine::checkDimension(const vector<double> &v) const {
    if (v.empty()) throw invalid_argument("Empty vector");
    else if (v.size() != dimension_) throw invalid_argument("Invalid vector size");
}

void VectorEngine::insert(const string& id, const vector<double>& values) {
    checkDimension(values);
    wal_.appendInsert(id, values);
    index_->upsert(id, values);
}

bool VectorEngine::remove(const string& id) {
    wal_.appendDelete(id);
    return index_->remove(id);
}

vector<SearchResult> VectorEngine::search(const vector<double>& query, size_t k) const {
    checkDimension(query);
    return index_->search(query, k, *distance_);
}

void VectorEngine::recover() {
    index_->clear();
    vector<LogEntry> vec = wal_.readAll();
    for (const auto& entry : vec) {
        if (entry.op == Op::Insert) index_->upsert(entry.id, entry.values);
        else if (entry.op == Op::Delete) index_->remove(entry.id);
    }
}
size_t VectorEngine::size() const {
    return index_->size();
}
size_t VectorEngine::dimension() const {
    return dimension_;
}
