#include <iostream>
#include <fstream>
#include <queue>
#include "bin/jason.h"
#include "src/eventData.h"
#include "src/metricTree.h"
using json=nlohmann::json;
using namespace std;
json get_content(const string& filename){
    ifstream ifp(filename);
    if(!ifp.is_open()){
        throw runtime_error(filename+"open fails");
    }
    json tmp;
    ifp>>tmp;
    return tmp;
}

int main() {
    //事件
    crucialEvents cru("../bin/bbcc.json");
    //getEventInfo();
    //配置
    json aa= get_content("../config/metric_tree.json");
    json bb= get_content("../config/metric_score.json");
    EvaluationMetric mm(aa,bb);
    for(auto& val:cru.M_cru_events){
        val["弹药价值"]=to_string((rand()%300)+10);
    }
    cru.colEvent(mm);
    cru.getEventInfo();
}
