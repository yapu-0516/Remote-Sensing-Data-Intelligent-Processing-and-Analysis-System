#ifndef POINTCLOUDDATA_H
#define POINTCLOUDDATA_H

#include <vector>
#include <string>
#include "DataObject.h"
#include "DataExporter.h"

struct Point3D
{
    double x, y, z;
    double intensity;
    int classification;

    Point3D(double x = 0, double y = 0, double z = 0,
            double intensity = 0, int cls = 0);

    Point3D operator+(const Point3D& other) const;
    Point3D operator-(const Point3D& other) const;
    double distanceTo(const Point3D& other) const;
};

class PointCloudData : public DataObject
{
private:
    std::vector<Point3D> points;
    double minX, maxX, minY, maxY, minZ, maxZ;

    void updateBounds();

public:
    PointCloudData(const std::string& id, const std::string& name, const std::string& path);
    PointCloudData(const PointCloudData& other);
    ~PointCloudData();

    void display() const override;
    DataObject* clone() const override;
    bool exportData(const std::string& format) const override;
    bool save(const std::string& filename) const override;
    bool load(const std::string& filename) override;
    std::string getType() const override { return "PointCloud"; }

    PointCloudData operator+(const PointCloudData& other) const;
    PointCloudData& operator+=(const PointCloudData& other);
    Point3D& operator[](int index);
    const Point3D& operator[](int index) const;

    void addPoint(const Point3D& point);
    void addPoints(const std::vector<Point3D>& points);
    int getPointCount() const;

    PointCloudData voxelFilter(double voxelSize) const;
    PointCloudData statisticalOutlierRemoval(int k, double stdDev) const;

    double getAverageHeight() const;
    double getHeightRange() const;
    void printStatistics() const;

    const std::vector<Point3D>& getPoints() const { return points; }
    double getMinX() const { return minX; }
    double getMaxX() const { return maxX; }
    double getMinY() const { return minY; }
    double getMaxY() const { return maxY; }
    double getMinZ() const { return minZ; }
    double getMaxZ() const { return maxZ; }
};

#endif