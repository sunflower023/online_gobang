#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <jsoncpp/json/json.h>

// 使用jsoncpp库进行多个数据对象的序列化
std::string serialize()
{
    // 1.将需要进行序列化的数据，存储在Json::Value对象中
    Json::Value root;
    root["name"] = "jim";
    root["age"] = 18;
    root["score"].append(96);
    root["score"].append(78.5);
    root["score"].append(82);
    // 2.实例化一个StreamWriterBuilder工厂类对象
    Json::StreamWriterBuilder swb;
    // 3.通过StreamWriteBuilder生产一个StreamWriter对象
    Json::StreamWriter* sw = swb.newStreamWriter();
    // 4.使用 StreamWriter对象对Json::Value中存储的数据进行序列化
    std::stringstream ss;
    int ret = sw->write(root,&ss);
    if(ret != 0)
    {
        std::cout << "json serialize failed!\n";
        return "";
    }
    std::cout << ss.str() << std::endl;
    delete sw;
    return ss.str();
}

void unSerialize(const std::string& str)
{
    //1. 实例化一个CharReaderBuilder工厂类对象
    Json::CharReaderBuilder crb;
    //2. 使用CharReaderBuilder工厂类生产一个CharReader对象
    Json::CharReader *cr = crb.newCharReader();
    //3. 定义一个Json::Value对象存储解析后的数据
    Json::Value root;
    std::string err;
    //4. 使用CharReader对象进行json格式字符串str的反序列化
    // parse(char *start,  char *end,  Json::Value *val,  string *err);
    bool ret = cr->parse(str.c_str(), str.c_str() + str.size(), &root, &err);
    if (ret == false) {
        std::cout << "json unserialize failed: " << err << std::endl;
        return;
    }
    //5. 逐个元素去访问Json::Value中的数据
    std::cout << "name:" << root["name"].asString()  << std::endl;
    std::cout << "age:" << root["age"].asInt()  << std::endl;
    int sz = root["score"].size();
    for (int i = 0; i < sz; i++) 
    {
        std::cout << "score: " << root["score"][i].asFloat() << std::endl;
    }
    delete cr;
}

int main()
{
    unSerialize(serialize());
    return 0;
}