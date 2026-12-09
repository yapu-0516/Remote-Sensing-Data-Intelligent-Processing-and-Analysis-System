#ifndef DATAOBJECT_H
#define DATAOBJECT_H

#include <string>
#include <map>
#include <iostream>
#include <ctime>

class DataObject
{
protected:
    std::string id;
    std::string name;
    std::string path;
    double size;
    time_t createTime;
    std::map<std::string, std::string> metadata;
    mutable int accessCount;

public:
    DataObject(const std::string& id, const std::string& name, const std::string& path);
    virtual ~DataObject();

    DataObject(const DataObject& other);
    DataObject& operator=(const DataObject& other);

    virtual void display() const = 0;
    virtual DataObject* clone() const = 0;
    virtual bool exportData(const std::string& format) const = 0;
    virtual bool save(const std::string& filename) const = 0;
    virtual bool load(const std::string& filename) = 0;

    virtual std::string getType() const { return "DataObject"; }
    virtual double getQualityScore() const { return 100.0; }
    virtual bool isValid() const { return true; }

    bool operator==(const DataObject& other) const { return id == other.id; }
    bool operator!=(const DataObject& other) const { return id != other.id; }
    bool operator<(const DataObject& other) const { return size < other.size; }

    operator std::string() const { return name + " (" + id + ")"; }
    operator double() const { return size; }

    std::string getId() const { accessCount++; return id; }
    std::string getName() const { accessCount++; return name; }
    std::string getPath() const { return path; }
    double getSize() const { return size; }
    time_t getCreateTime() const { return createTime; }
    int getAccessCount() const { return accessCount; }

    void addMetadata(const std::string& key, const std::string& value);
    std::string getMetadata(const std::string& key) const;
    bool hasMetadata(const std::string& key) const;
    void removeMetadata(const std::string& key);

    static int getTotalObjects();
    static void resetTotalObjects();

protected:
    void updateSize(double newSize);
    void setPath(const std::string& newPath);

private:
    static int totalObjects;
};

#endif