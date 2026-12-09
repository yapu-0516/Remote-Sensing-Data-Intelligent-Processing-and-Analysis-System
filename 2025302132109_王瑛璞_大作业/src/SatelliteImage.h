#ifndef SATELLITEIMAGE_H
#define SATELLITEIMAGE_H

#include <string>
#include <vector>
#include "Pixel.h"
#include "DataObject.h"

class SatelliteImage : public DataObject
{
private:
    int width;
    int height;
    int bands;
    std::string sensorType;
    double cloudCover;
    double acquisitionTime;
    std::vector<std::vector<Pixel<double>>> data;
    std::vector<double> bandStatistics;

    void calculateStatistics();
    void validateCoordinates(int x, int y) const;

public:
    SatelliteImage(const std::string& id, const std::string& name, const std::string& path,
                   int w, int h, int b, const std::string& sensor, double time = 0);

    SatelliteImage(const SatelliteImage& other);

    ~SatelliteImage();

    SatelliteImage& operator=(const SatelliteImage& other);

    void display() const override;
    DataObject* clone() const override;
    bool exportData(const std::string& format) const override;
    bool save(const std::string& filename) const override;
    bool load(const std::string& filename) override;
    std::string getType() const override { return "SatelliteImage"; }
    double getQualityScore() const override;
    bool isValid() const override;

    SatelliteImage operator+(const SatelliteImage& other) const;
    SatelliteImage operator-(const SatelliteImage& other) const;
    SatelliteImage operator*(double factor) const;
    SatelliteImage operator/(double divisor) const;
    SatelliteImage& operator+=(const SatelliteImage& other);
    SatelliteImage& operator-=(const SatelliteImage& other);

    bool operator==(const SatelliteImage& other) const;
    bool operator!=(const SatelliteImage& other) const;

    std::vector<Pixel<double>>& operator[](int row);
    const std::vector<Pixel<double>>& operator[](int row) const;

    operator double() const { return cloudCover; }
    operator std::string() const;

    SatelliteImage getSubImage(int x, int y, int w, int h) const;

    std::vector<double> getBandValues(int band) const;
    SatelliteImage extractBand(int band) const;

    std::vector<std::vector<double>> calculateNDVI() const;
    std::vector<std::vector<double>> calculateNDWI() const;
    std::vector<std::vector<double>> calculateSAVI(double L = 0.5) const;
    std::vector<std::vector<double>> calculateTemperature() const;

    double getMeanValue() const;
    double getStdDev() const;
    double getMinValue() const;
    double getMaxValue() const;
    void printStatistics() const;

    void applyGaussianBlur(double sigma);
    void applyMedianFilter(int kernelSize);
    void normalize();
    void resample(int newWidth, int newHeight);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getBands() const { return bands; }
    std::string getSensorType() const { return sensorType; }
    double getCloudCover() const { return cloudCover; }
    double getAcquisitionTime() const { return acquisitionTime; }

    void setCloudCover(double cover);
    void setAcquisitionTime(double time);

    static SatelliteImage createRandomImage(const std::string& id, int w, int h);
    static SatelliteImage createConstantImage(const std::string& id, int w, int h,
                                               const Pixel<double>& value);

    bool loadImage(const std::string& filename);
    bool saveImage(const std::string& filename) const;
};

#endif