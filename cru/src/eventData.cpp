#ifndef CRUCIALEVENTS_EVENTDATA_H
#define CRUCIALEVENTS_EVENTDATA_H

#include "eventData.h"
#include <fstream>
#include <iostream>
#include "../bin/jason.h"
#include <algorithm>
using namespace std;
using json=nlohmann::json;
Events::Events(const string &filename) {
    ifstream ifp(filename);
    /*打开失败*/
    if(!ifp.is_open()){
        throw runtime_error(filename+"open fails");
    }
    json js;
    string lines;
    //每一行是一个标准的json文件
    int count=0;
    while(getline(ifp,lines)){
        js=json::parse(lines);
        if(!js.count("eventList")) continue;
        //把js.count(“eventList”)按元组存储
        json eve=js.at("eventList");
        if(eve.is_array()){
            for(const auto& elem:eve){
                //这里面是eventList的一个事件
                unordered_map<string,string> mp;
                for(auto& [key,value]:elem.items()){
                    mp[key]=value;
                }
                M_events.push_back(mp);
            }
        }
    }

}

void Events::getEventInfo() {
    for(auto& val:M_events){
        for(auto& [k,v]:val){
            cout<<"("<<k<<","<<v<<")"<<endl;
        }
        cout<<"___________________________"<<endl;
    }
}
//从所有事件中找关键事件
//依据message内容
crucialEvents::crucialEvents(const std::string &filename): Events(filename){
    for(auto& val:M_events){
            if(!val.count("message")){
                continue;
            }
            if(val.at("message") =="被消灭"){
                M_cru_events.push_back(val);
            }
    }
}

void crucialEvents::getEventInfo() {
    for(auto& val:M_cru_events){
        for(auto& [k,v]:val){
            cout<<"("<<k<<","<<v<<")"<<endl;
        }
        cout<<"___________________________"<<endl;
    }
}
void crucialEvents::do_sort_cruevent(){
    int num=M_cru_events.size();
    for(int i=0;i<num-1;i++){
        int minIndex=i;
        for(int j=i+1;j<num;j++){
            int aa=stoi(M_cru_events[j].at("弹药消耗价值"));
            int bb=stoi(M_cru_events[minIndex].at("弹药消耗价值"));
            if(aa<bb){
                minIndex=j;
            }
        }
        swap(M_cru_events[i],M_cru_events[minIndex]);
    }
    reverse(M_cru_events.begin(),M_cru_events.end());
}
void crucialEvents::colEvent(const EvaluationMetric& data){
    //首先：mp["name"]=num
    unordered_map<string,json> mp;
    for(auto& val:data.score_js){
        mp[val.at("name")]=val.at("num");
    }
    for(auto& val:M_cru_events){
        if(val["side"]=="Red"){
            //补充所需值
            val.insert({"弹药消耗价值",\
                      to_string(int(mp["弹药消耗价值(红方)"])-stoi(val["弹药价值"]))});
            val.insert({"我方战损情况",to_string(mp["我方战损情况"])});
        }else if(val["side"]=="Blue"){
            val.insert({"弹药消耗价值",to_string(mp["弹药消耗价值(红方)"])});
            val.insert({"蓝方战损情况",to_string(mp["蓝方战损情况"])});
        }
    }
    //排序
    do_sort_cruevent();
}
#endif //CRUCIALEVENTS_EVENTDATA_H