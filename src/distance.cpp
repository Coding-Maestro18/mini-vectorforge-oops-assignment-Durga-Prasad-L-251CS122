#include "../include/vectorforge/distance.hpp"
#include <cmath>
#include <stdexcept>
using namespace std;

double L2Distance::getDistance(const std::vector<double>& v1,
                               const std::vector<double>& v2) const {
    if(v1.size()!=v2.size()) throw invalid_argument("Size of Vectors not Equal");
    if(!v1.size()) throw invalid_argument("Empty Vectors Not Allowed");
    int n = v1.size();
    double dis_sqr = 0;
    for(int i=0; i<n; i++) dis_sqr += (v1[i]-v2[i])*(v1[i]-v2[i]);
    return sqrt(dis_sqr);
}

double CosineDistance::getDistance(const vector<double> &v1, const vector<double> &v2) const{
    if(v1.size()!=v2.size()) throw invalid_argument("Size of Vectors not Equal");
    if(!v1.size()) throw invalid_argument("Empty Vectors Not Allowed");
    int n = v1.size();
    double num = 0;
    double modv1_sqr = 0;
    double modv2_sqr = 0;
    for(int i=0; i<n; i++){
        num += v1[i]*v2[i];
        modv1_sqr += v1[i]*v1[i];
        modv2_sqr += v2[i]*v2[i];
    }
    if(!(modv1_sqr && modv2_sqr)) throw invalid_argument("Mod of Vector is Zero | Not Valid for Cosine");
    double modv1 = sqrt(modv1_sqr);
    double modv2 = sqrt(modv2_sqr);
    return 1.0 - num/(modv1*modv2);
}

double DotDistance::getDistance(const vector<double> &v1, const vector<double> &v2) const{
    if(v1.size()!=v2.size()) throw invalid_argument("Size of Vectors not Equal");
    if(!v1.size()) throw invalid_argument("Empty Vectors Not Allowed");
    double dot_prod = 0;
    int n = v1.size();
    for(int i=0; i<n; i++) dot_prod += v1[i]*v2[i];
    return -dot_prod;
}

unique_ptr<Distance> choose_dis(const string &kind){
    if(kind=="cosine") return make_unique<CosineDistance>();
    else if(kind=="l2") return make_unique<L2Distance>();
    else if(kind=="dot") return make_unique<DotDistance>();
    else throw invalid_argument("Invalid Distance Type | Choose one of cosine, L2 or dot");
}