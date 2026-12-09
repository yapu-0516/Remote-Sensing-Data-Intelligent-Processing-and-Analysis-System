#include "DataObject.h"
#include <iostream>
// 定义静态成员变量
int DataObject::totalObjects = 0;

// 构造函数实现
DataObject::DataObject(const std::string& id, const std::string& name, const std::string& path)
    : id(id), name(name), path(path), size(0.0),
      createTime(std::time(nullptr)), accessCount(0) 
{
    totalObjects++;
    std::cout << "DataObject created: " << id << std::endl;
}

// 析构函数实现
DataObject::~DataObject() {
    std::cout << "DataObject destroyed: " << id << std::endl;
}

// 拷贝构造函数实现
DataObject::DataObject(const DataObject& other) :
    id(other.id), name(other.name), path(other.path), size(other.size), 
    createTime(other.createTime), metadata(other.metadata), accessCount(0)
{
    totalObjects++;
    std::cout << "Object Coped" << std::endl;
}

// 赋值运算符实现
DataObject& DataObject::operator=(const DataObject& other)
{
    if (this != &other) {  // 防止自赋值
        id = other.id;
        name = other.name;
        path = other.path;
        size = other.size;
        createTime = other.createTime;
        metadata = other.metadata;
        accessCount = other.accessCount;
    }
    return *this;
}

// 元数据操作实现
void DataObject::addMetadata(const std::string& key, const std::string& value)
{
    metadata[key] = value;
}

std::string DataObject::getMetadata(const std::string& key) const
{
    auto it = metadata.find(key);
    if (it != metadata.end()) {
        return it->second;
    }
    return "";  // 未找到返回空字符串
}

bool DataObject::hasMetadata(const std::string& key) const
{
    return metadata.find(key) != metadata.end();
}

void DataObject::removeMetadata(const std::string& key)
{
    auto it = metadata.find(key);
    if (it != metadata.end()) {
        metadata.erase(it);
        std::cout << "Remove Successfully" << std::endl;
        return;
    }
    std::cout << "Remove Unsuccessfully" << std::endl;
}

// 静态成员函数实现
int DataObject::getTotalObjects()
{
    return totalObjects;
}

void DataObject::resetTotalObjects()
{
    totalObjects = 0;
}

// 保护成员函数实现
void DataObject::updateSize(double newSize)
{
    size = newSize;
}

void DataObject::setPath(const std::string& newPath)
{
    path = newPath;
}
