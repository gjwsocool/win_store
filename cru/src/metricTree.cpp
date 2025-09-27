//
// Created by gjw on 2025/2/27.
//
#include "metricTree.h"
#include <iostream>
#include <queue>
#include <fstream>
using json=nlohmann::json;
using namespace std;
EvaluationMetric::EvaluationMetric(const json &aa,const json& bb) {
    atomic_js= get_atomic_vec(aa);
    get_score_vec(bb);
}
vector<json> EvaluationMetric::get_atomic_vec(const json& m_config) {
    //存储原子指标结果
    vector<json> ret;
    for(const auto& val:m_config.at("sub_node")){
        if(val.at("node_type")=="atomic"){
            ret.push_back(val);
            continue;
        }else if(val.at("node_type")=="composite"){
             //auto vec_ret=std::move(get_atomic_vec(val));
            auto tmp=get_atomic_vec(val);
           // ret.insert(ret.end(),std::make_move_iterator(vec_ret.begin()), std::make_move_iterator(vec_ret.end()));
           for(auto& elem:tmp){
               ret.push_back(elem);
           }
        }
    }
    return ret;
}

void EvaluationMetric::get_score_vec(const json& js){
    queue<json> que;
    que.push(js);
    while(!que.empty()){
        auto tmp=que.front();
        que.pop();
        //存储
        score_js.push_back({{"name", tmp.at("name")},{"num",tmp.at("num")},{"formula",tmp.at("formula")}});
        for(auto& val:tmp.at("children")){
            que.push(val);
        }
    }
}
