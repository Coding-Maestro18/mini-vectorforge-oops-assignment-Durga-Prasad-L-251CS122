#include "vectorforge/index.hpp"
#include<algorithm>
using namespace std;

void FlatIndex::upsert(const std::string& id, const std::vector<double> &values) {
    mpp[id] = values;
}

bool FlatIndex::remove(const std::string &id) {
    size_t s = mpp.erase(id);
    if (!s) return false;
    return true;
}

vector<SearchResult> FlatIndex::search(const std::vector<double> &query, std::size_t k, const Distance& d) const{
    if (!k || mpp.empty()) return {};
    vector<SearchResult> res;
    res.reserve(mpp.size());
    for (const auto& [id, values] : mpp) res.push_back({id, d.getDistance(query, values)});
    size_t s = min(res.size(), k);
    partial_sort(res.begin(), res.begin()+s, res.end(), [](const SearchResult& lhs, const SearchResult& rhs) {
        if (lhs.distance != rhs.distance) return lhs.distance<rhs.distance;
        return lhs.id<rhs.id;
    });
    return vector<SearchResult>(res.begin(), res.begin() + s);
}

size_t FlatIndex::size() const {
    return mpp.size();
}

void FlatIndex::clear() {
    mpp.clear();
}