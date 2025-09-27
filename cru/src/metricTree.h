//
// Created by gjw on 2025/2/27.
//
#ifndef CRUCIALEVENTS_METRICTREE_H
#define CRUCIALEVENTS_METRICTREE_H
#include "../bin/jason.h"
#include <vector>
using json=nlohmann::json;
using namespace std;
class EvaluationMetric{
public:
    EvaluationMetric(const json&,const json&);
    vector<json> atomic_js;
    vector<json> score_js;
private:
    vector<json> get_atomic_vec(const json&);
    void get_score_vec(const json&);
};
#endif //CRUCIALEVENTS_METRICTREE_H
