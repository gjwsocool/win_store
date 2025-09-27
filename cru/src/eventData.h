//
// Created by gjw on 2025/2/25.
//
#ifndef CRUCIALEVENTS
#define CRUCIALEVENTS
#include <string>
#include <vector>
#include <unordered_map>
#include "metricTree.h"
using namespace std;
//所有事件
class Events{
public:
    explicit Events(const string& filename);
    virtual void getEventInfo();
    //unordered_map<string,string>是一个事件，存储所有的k,v
    //vector是事件的集合
    vector<unordered_map<string,string>> M_events;

};
//关键事件
class crucialEvents:public Events{
public:
    void do_sort_cruevent();
    explicit crucialEvents(const string& filename);
    void colEvent(const EvaluationMetric& data);
    vector<unordered_map<string,string>> M_cru_events;
    void getEventInfo() override;
};
#endif //CRUCIALEVENTS
