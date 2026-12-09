#define _CRT_SECURE_NO_WARNINGS 
#include "PointCloudData.h"
#include "DataExporter.h"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>
#include <stdexcept>
using namespace std;
// Point3D 构造函数
Point3D::Point3D(double x, double y, double z, double intensity, int cls) 
    : x(x), y(y), z(z), intensity(intensity), classification(cls) {}
// 运算符重载：点的加法
Point3D Point3D::operator+(const Point3D& other) const 
{
    return Point3D(x + other.x, y + other.y, z + other.z, 
                   intensity + other.intensity, classification);
}
// 运算符重载：点的减法
Point3D Point3D::operator-(const Point3D& other) const 
{
    return Point3D(x - other.x, y - other.y, z - other.z, 
                   intensity - other.intensity, classification);
}
// 计算两点之间的距离
double Point3D::distanceTo(const Point3D& other) const 
{
    double dx = x - other.x;
    double dy = y - other.y;
    double dz = z - other.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}
// PointCloudData 构造函数
PointCloudData::PointCloudData(const std::string& id, const std::string& name, const std::string& path) 
    : DataObject(id, name, path), 
      minX(0), maxX(0), minY(0), maxY(0), minZ(0), maxZ(0)
{
    // 初始化边界框
    updateBounds();
}

// 拷贝构造函数
PointCloudData::PointCloudData(const PointCloudData& other) 
    : DataObject(other), 
      points(other.points), 
      minX(other.minX), maxX(other.maxX), 
      minY(other.minY), maxY(other.maxY), 
      minZ(other.minZ), maxZ(other.maxZ) {}

// 析构函数
PointCloudData::~PointCloudData() {}

// 更新边界框
void PointCloudData::updateBounds() 
{
    if (points.empty()) 
    {
        std::cout << "Warning: No points available." << std::endl;
        minX = maxX = minY = maxY = minZ = maxZ = 0;
        return;
    }
    minX = maxX = points[0].x;
    minY = maxY = points[0].y;
    minZ = maxZ = points[0].z;
    for (const auto& point : points) {
        minX = std::min(minX, point.x);
        maxX = std::max(maxX, point.x);
        minY = std::min(minY, point.y);
        maxY = std::max(maxY, point.y);
        minZ = std::min(minZ, point.z);
        maxZ = std::max(maxZ, point.z);
    }
}
// 显示点云信息
void PointCloudData::display() const 
{
    cout << "PointCloudData: " << getName() << " (" << getId() << ")" << endl;
    cout << "Points: " << points.size() << endl;
    cout << "Bounds: X[" << minX << ", " << maxX << "], "
              << "Y[" << minY << ", " << maxY << "], "
              << "Z[" << minZ << ", " << maxZ << "]" << endl;
    cout << "Path: " << getPath() << endl;
    std::cout << "Size: " << getSize() << " MB" << std::endl;
}

// 克隆点云
DataObject* PointCloudData::clone() const   
{
    return new PointCloudData(*this);
}

// 导出数据
bool PointCloudData::exportData(const std::string& format) const 
{
    if (format == "txt")
     {
        std::string filename = getPath() + "/" + getName() + ".txt";
        std::ofstream file(filename);
        if (!file.is_open()) return false;
        for (const auto& point : points)
         {
            file << point.x << " " << point.y << " " << point.z << " " 
                 << point.intensity << " " << point.classification << endl;
        }
        file.close();
        return true;
    }
    else if (format == "csv" || format == "json") {
        // 使用DataExporter进行导出
        DataExporter exporter(getPath());
        vector<DataObject*> dataList = { const_cast<PointCloudData*>(this) };
        int success = exporter.batchExport(dataList, format);
        return success > 0;
    }
    return false;
}

// 运算符重载：点云加法
PointCloudData PointCloudData::operator+(const PointCloudData& other) const 
{
    PointCloudData result(*this);
    result += other;
    return result;
}

// 运算符重载：点云加法赋值
PointCloudData& PointCloudData::operator+=(const PointCloudData& other) 
{
    points.insert(points.end(), other.points.begin(), other.points.end());
    updateBounds();
    return *this;
}

// 运算符重载：下标访问
Point3D& PointCloudData::operator[](int index) 
{
    if (index < 0 || index >= static_cast<int>(points.size())) 
    {
        throw std::out_of_range("Index out of range");
    }
    return points[index];
}

// 运算符重载：常量下标访问
const Point3D& PointCloudData::operator[](int index) const 
{
    if (index < 0 || index >= static_cast<int>(points.size()))
    {
        throw out_of_range("Index out of range");
    }
    return points[index];
}

// 添加单个点
void PointCloudData::addPoint(const Point3D& point)
{
    points.push_back(point);
    updateBounds();
}

// 添加多个点
void PointCloudData::addPoints(const std::vector<Point3D>& newPoints) 
{
    points.insert(points.end(), newPoints.begin(), newPoints.end());
    updateBounds();
}

// 获取点的数量
int PointCloudData::getPointCount() const 
{
    return points.size();
}

// 体素滤波
PointCloudData PointCloudData::voxelFilter(double voxelSize) const 
{
    if (voxelSize <= 0)
    {
        return *this;
    }
    PointCloudData result(getId(), getName() + "_filtered", getPath());
    // map存储体素中心点
    std::map<std::tuple<int, int, int>, Point3D> voxelMap;
    for (const auto& point : points) 
    {
        // 计算体素坐标
        int vx = static_cast<int>(point.x / voxelSize);
        int vy = static_cast<int>(point.y / voxelSize);
        int vz = static_cast<int>(point.z / voxelSize);
        
        auto key = std::make_tuple(vx, vy, vz);
        if (voxelMap.find(key) == voxelMap.end())
        {
            voxelMap[key] = point;
        }
    }
    
    // 将体素中心点添加到结果中
    for (const auto& pair : voxelMap) 
    {
        result.addPoint(pair.second);
    }
    return result;
}
// 统计离群点移除
PointCloudData PointCloudData::statisticalOutlierRemoval(int k, double stdDev) const 
{
    if (k <= 0 || points.size() <= k) 
    {
        return *this;
    }
    
    PointCloudData result(getId(), getName() + "_filtered", getPath());
    std::vector<double> distances(points.size(), 0.0);
    // 计算每个点到最近k个点的平均距离
    for (size_t i = 0; i < points.size(); ++i) 
    {
        std::vector<double> dists;
        for (size_t j = 0; j < points.size(); ++j) 
        {
            if (i != j) 
            {
                dists.push_back(points[i].distanceTo(points[j]));
            }
        }
        
        // 排序并取前k个
        std::sort(dists.begin(), dists.end());
        double sum = 0.0;
        for (int j = 0; j < k && j < static_cast<int>(dists.size()); ++j) 
        {
            sum += dists[j];
        }
        distances[i] = sum / k;
    }
    
    // 计算平均距离的均值和标准差
    double mean = 0.0;
    for (double d : distances) mean += d;
    mean /= distances.size();
    
    double variance = 0.0;
    for (double d : distances) variance += (d - mean) * (d - mean);
    variance /= distances.size();
    double DevDistance = std::sqrt(variance);
    
    // 保留在均值±stdDev*标准差范围内的点
    for (size_t i = 0; i < points.size(); ++i) 
    {
        if (distances[i] <= mean + stdDev * DevDistance)
        {
            result.addPoint(points[i]);
        }
    }
    
    return result;
}

// 获取平均高度
double PointCloudData::getAverageHeight() const 
{
    if (points.empty()) return 0.0;
    
    double sum = 0.0;
    for (const auto& point : points)
    {
        sum += point.z;
    }
    return sum / points.size();
}

// 获取高度范围
double PointCloudData::getHeightRange() const 
{
    return maxZ - minZ;
}

// 打印统计信息
void PointCloudData::printStatistics() const 
{
    std::cout << "Point Cloud Statistics:" << std::endl;
    cout << "Point Cloud Statistics:" << endl;
    cout << "Total points: " << points.size() << endl;
    cout << "Average height: " << getAverageHeight() << endl;
    cout << "Height range: " << getHeightRange() << endl;
    cout << "Bounds: X[" << minX << ", " << maxX << "], "
              << "Y[" << minY << ", " << maxY << "], "
              << "Z[" << minZ << ", " << maxZ << "]" <<endl;
}

bool PointCloudData::save(const std::string& filename) const 
{
    ofstream file(filename, ios::binary);
    if (!file.is_open()) return false;
    
    int pointCount = points.size();
    file.write(reinterpret_cast<const char*>(&pointCount), sizeof(int));
    
    file.write(reinterpret_cast<const char*>(&minX), sizeof(double));
    file.write(reinterpret_cast<const char*>(&maxX), sizeof(double));
    file.write(reinterpret_cast<const char*>(&minY), sizeof(double));
    file.write(reinterpret_cast<const char*>(&maxY), sizeof(double));
    file.write(reinterpret_cast<const char*>(&minZ), sizeof(double));
    file.write(reinterpret_cast<const char*>(&maxZ), sizeof(double));
    
    for (const auto& point : points) {
        file.write(reinterpret_cast<const char*>(&point.x), sizeof(double));
        file.write(reinterpret_cast<const char*>(&point.y), sizeof(double));
        file.write(reinterpret_cast<const char*>(&point.z), sizeof(double));
        file.write(reinterpret_cast<const char*>(&point.intensity), sizeof(double));
        file.write(reinterpret_cast<const char*>(&point.classification), sizeof(int));
    }
    
    file.close();
    return true;
}

bool PointCloudData::load(const std::string& filename) 
{
    ifstream file(filename, ios::binary);
    if (!file.is_open()) return false;
    
    int pointCount;
    file.read(reinterpret_cast<char*>(&pointCount), sizeof(int));
    
    file.read(reinterpret_cast<char*>(&minX), sizeof(double));
    file.read(reinterpret_cast<char*>(&maxX), sizeof(double));
    file.read(reinterpret_cast<char*>(&minY), sizeof(double));
    file.read(reinterpret_cast<char*>(&maxY), sizeof(double));
    file.read(reinterpret_cast<char*>(&minZ), sizeof(double));
    file.read(reinterpret_cast<char*>(&maxZ), sizeof(double));
    
    points.resize(pointCount);
    for (int i = 0; i < pointCount; ++i) {
        Point3D point;
        file.read(reinterpret_cast<char*>(&point.x), sizeof(double));
        file.read(reinterpret_cast<char*>(&point.y), sizeof(double));
        file.read(reinterpret_cast<char*>(&point.z), sizeof(double));
        file.read(reinterpret_cast<char*>(&point.intensity), sizeof(double));
        file.read(reinterpret_cast<char*>(&point.classification), sizeof(int));
        points[i] = point;
    }
    
    file.close();
    return true;
}
