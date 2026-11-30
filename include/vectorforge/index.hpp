#pragma once
#include<string>
#include<vector>
#include<unordered_map>
#include "vectorforge/distance.hpp"

struct SearchResult {
    std::string id;
    double distance;
};

class VectorIndex {
public:
    virtual void upsert(const std::string& id, const std::vector<double> &values) = 0;
    virtual bool remove(const std::string &id) = 0;
    virtual std::vector<SearchResult> search(const std::vector<double> &query, std::size_t k, const Distance& d) const = 0;
    virtual std::size_t size() const = 0;
    virtual ~VectorIndex() = default;
    virtual void clear() = 0;
};

class FlatIndex : public VectorIndex {
private:
    std::unordered_map<std::string, std::vector<double>> mpp;
public:
    void upsert(const std::string& id, const std::vector<double> &values) override;
    bool remove(const std::string &id) override;
    std::vector<SearchResult> search(const std::vector<double> &query, std::size_t k, const Distance& d) const override;
    std::size_t size() const override;
    void clear() override;
};