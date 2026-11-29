#pragma once
#include <memory>
#include <vector>
#include <string>
using namespace std;

#include<bits/stdc++.h>

class Distance{
    public:
    virtual double getDistance(const std::vector<double> &v1, const std::vector<double> &v2) const = 0;
    virtual ~Distance() = default;
};

class CosineDistance : public Distance{
    public:
    double getDistance(const std::vector<double> &v1, const std::vector<double> &v2) const override;
};

class L2Distance : public Distance{
    public:
    double getDistance(const std::vector<double> &v1, const std::vector<double> &v2) const override;
};

class DotDistance : public Distance{
    public:
    double getDistance(const std::vector<double> &v1, const std::vector<double> &v2) const override;
};

unique_ptr<Distance> choose_dis(const std::string &kind);
