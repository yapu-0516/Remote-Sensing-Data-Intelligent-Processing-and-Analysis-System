#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <vector>
#include <map>
#include <set>
#include <string>
#include <functional>
#include <iostream>
#include <algorithm>

template<typename T>
class DataManager
{
private:
    std::vector<T> dataList;
    std::map<std::string, std::vector<T>> categoryMap;
    std::set<T> uniqueData;
    mutable int operationCount;

    void updateCategory(const T& data)
    {
        std::string type = data.getType();
        categoryMap[type].push_back(data);
    }

    void rebuildIndex()
    {
        categoryMap.clear();
        uniqueData.clear();

        for (const auto& data : dataList)
        {
            uniqueData.insert(data);
            updateCategory(data);
        }
    }

public:
    DataManager() : operationCount(0)
    {
        std::cout << "DataManager initialized successfully" << std::endl;
    }

    ~DataManager()
    {
        std::cout << "DataManager destroyed. Total operations: "
            << operationCount << std::endl;
    }

    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;

    void addData(const T& data)
    {
        if (uniqueData.find(data) != uniqueData.end())
        {
            std::cout << "Data already exists: " << data.getId() << std::endl;
            return;
        }

        dataList.push_back(data);
        uniqueData.insert(data);
        updateCategory(data);
        operationCount++;

        std::cout << "Added: " << data.getId() << std::endl;
    }

    void removeData(const std::string& id)
    {
        for (auto it = dataList.begin(); it != dataList.end(); ++it)
        {
            if ((*it).getId() == id)
            {
                T data = *it;
                dataList.erase(it);
                uniqueData.erase(data);
                std::string category = data.getType();
                auto& categoryList = categoryMap[category];
                auto catIt = std::find(categoryList.begin(), categoryList.end(), data);
                if (catIt != categoryList.end())
                {
                    categoryList.erase(catIt);
                }
                if (categoryList.empty())
                {
                    categoryMap.erase(category);
                }
                operationCount++;
                return;
            }
        }
        std::cout << "Data not found: " << id << std::endl;
    }

    T findData(const std::string& id) const
    {
        for (const auto& data : dataList)
        {
            if (data.getId() == id)
            {
                return data;
            }
        }
        throw std::runtime_error("Data not found: " + id);
    }

    bool contains(const std::string& id) const
    {
        for (const auto& data : dataList)
        {
            if (data.getId() == id)
            {
                return true;
            }
        }
        return false;
    }

    void clear()
    {
        dataList.clear();
        categoryMap.clear();
        uniqueData.clear();
        operationCount = 0;
        std::cout << "All data cleared" << std::endl;
    }

    void addDataList(const std::vector<T>& newDataList)
    {
        for (const auto& data : newDataList)
        {
            addData(data);
        }
    }

    std::vector<T> getDataByType(const std::string& type) const
    {
        auto it = categoryMap.find(type);
        if (it != categoryMap.end())
        {
            return it->second;
        }
        return std::vector<T>();
    }

    std::vector<T> sortBySize() const
    {
        std::vector<T> result = dataList;
        std::sort(result.begin(), result.end(),
            [](const T& a, const T& b)
            {
                double sizeA = a.getSize();
                double sizeB = b.getSize();
                return sizeA < sizeB;
            });
        return result;
    }

    std::vector<T> sortByName() const
    {
        std::vector<T> result = dataList;
        std::sort(result.begin(), result.end(),
            [](const T& a, const T& b)
            {
                return a.getName() < b.getName();
            });
        return result;
    }

    std::vector<T> sortByTime() const
    {
        std::vector<T> result = dataList;
        std::sort(result.begin(), result.end(),
            [](const T& a, const T& b)
            {
                return a.getCreateTime() < b.getCreateTime();
            });
        return result;
    }

    std::vector<T> filter(std::function<bool(const T&)> condition) const
    {
        std::vector<T> result;
        std::copy_if(dataList.begin(), dataList.end(),
            std::back_inserter(result), condition);
        return result;
    }

    double getTotalSize() const
    {
        double result = 0.0;
        for (const auto& data : dataList)
        {
            result += data.getSize();
        }
        return result;
    }

    int getCount() const
    {
        return dataList.size();
    }

    std::map<std::string, int> getTypeStatistics() const
    {
        std::map<std::string, int> result;
        for (const auto& data : dataList)
        {
            result[data.getType()]++;
        }
        return result;
    }

    void printStatistics() const
    {
        std::cout << "\n========== Statistics ==========" << std::endl;
        std::cout << "Total items: " << getCount() << std::endl;
        std::cout << "Total size: " << getTotalSize() << std::endl;
        auto stats = getTypeStatistics();
        for (const auto& pair : stats)
        {
            std::cout << pair.first << ": " << pair.second << std::endl;
        }
        std::cout << "Total operations: " << operationCount << std::endl;
        std::cout << "================================\n" << std::endl;
    }

    T& operator[](int index)
    {
        if (index < 0 || index >= static_cast<int>(dataList.size()))
        {
            throw std::out_of_range("Index out of range");
        }
        return dataList[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= static_cast<int>(dataList.size()))
        {
            throw std::out_of_range("Index out of range");
        }
        return dataList[index];
    }

    DataManager<T> operator+(const DataManager<T>& other) const
    {
        DataManager<T> result;
        for (const auto& data : dataList)
        {
            result.addData(data);
        }
        for (const auto& data : other.dataList)
        {
            result.addData(data);
        }
        return result;
    }

    DataManager<T>& operator+=(const DataManager<T>& other)
    {
        for (const auto& data : other.dataList)
        {
            addData(data);
        }
        return *this;
    }

    typename std::vector<T>::iterator begin() { return dataList.begin(); }
    typename std::vector<T>::iterator end() { return dataList.end(); }
    typename std::vector<T>::const_iterator begin() const { return dataList.begin(); }
    typename std::vector<T>::const_iterator end() const { return dataList.end(); }

    template<typename Func>
    void forEach(Func func) const
    {
        for (const auto& data : dataList)
        {
            func(data);
        }
    }

    template<typename ResultType>
    std::vector<ResultType> transform(std::function<ResultType(const T&)> func) const
    {
        std::vector<ResultType> result;
        result.reserve(dataList.size());
        for (const auto& data : dataList)
        {
            result.push_back(func(data));
        }
        return result;
    }

    static DataManager<T> merge(const DataManager<T>& a, const DataManager<T>& b)
    {
        return a + b;
    }
};

#endif