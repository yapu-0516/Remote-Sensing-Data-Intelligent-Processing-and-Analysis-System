#define _CRT_SECURE_NO_WARNINGS
#include "SatelliteImage.h"
#include "Algorithms.h"
#include "DataExporter.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <algorithm>
#include <cmath>

using namespace std;
using namespace cv;

// 构造函数
SatelliteImage::SatelliteImage(const std::string& id, const std::string& name, const std::string& path,
                               int w, int h, int b, const std::string& sensor, double time)
    : DataObject(id, name, path), width(w), height(h), bands(b), 
      sensorType(sensor), cloudCover(0.0), acquisitionTime(time)
{
    data.resize(height, vector<Pixel<double>>(width));
    bandStatistics.resize(bands, 0.0);
    calculateStatistics();
}

// 拷贝构造函数
SatelliteImage::SatelliteImage(const SatelliteImage& other)
    : DataObject(other), width(other.width), height(other.height), bands(other.bands),
      sensorType(other.sensorType), cloudCover(other.cloudCover), 
      acquisitionTime(other.acquisitionTime), data(other.data),
      bandStatistics(other.bandStatistics) {}

// 析构函数
SatelliteImage::~SatelliteImage() {}

// 赋值运算符
SatelliteImage& SatelliteImage::operator=(const SatelliteImage& other)
{
    if (this != &other) 
    {
        DataObject::operator=(other);
        width = other.width;
        height = other.height;
        bands = other.bands;
        sensorType = other.sensorType;
        cloudCover = other.cloudCover;
        acquisitionTime = other.acquisitionTime;
        data = other.data;
        bandStatistics = other.bandStatistics;
    }
    return *this;
}

// 计算统计信息
void SatelliteImage::calculateStatistics() 
{
    if (data.empty() || data[0].empty()) return;
    for (int b = 0; b < bands; ++b)
    {
        double sum = 0.0;
        for (int i = 0; i < height; ++i)
            for (int j = 0; j < width; ++j)
                sum += data[i][j][b];
        bandStatistics[b] = sum / (width * height);
    }
}

// 坐标验证
void SatelliteImage::validateCoordinates(int x, int y) const 
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw out_of_range("Out of range");
}

// 显示影像信息
void SatelliteImage::display() const 
{
    cout << "SatelliteImage: " << getName() << " (" << getId() << ")" << endl;
    cout << "Size: " << width << "x" << height << " (" << bands << " bands)" << endl;
    cout << "Sensor: " << sensorType << endl;
    cout << "Cloud Cover: " << cloudCover << "%" << endl;
    cout << "Acquisition Time: " << acquisitionTime << endl;
}

// 克隆影像
DataObject* SatelliteImage::clone() const
{
    return new SatelliteImage(*this);
}

// 导出数据
bool SatelliteImage::exportData(const std::string& format) const
{
    if (format == "txt") {
        ofstream file(getPath() + "/" + getName() + ".txt");
        if (!file.is_open()) return false;
        file << width << " " << height << " " << bands << endl;
        for (int i = 0; i < height; ++i)
            for (int j = 0; j < width; ++j)
                file << data[i][j] << endl;
        file.close();
        return true;
    }
    else if (format == "csv" || format == "json") {
        // 使用DataExporter进行导出
        DataExporter exporter(getPath());
        vector<DataObject*> dataList = { const_cast<SatelliteImage*>(this) };
        int success = exporter.batchExport(dataList, format);
        return success > 0;
    }
    return false;
}

// 获取质量分数
double SatelliteImage::getQualityScore() const 
{
    return max(0.0, 100.0 - cloudCover);
}

// 检查有效性
bool SatelliteImage::isValid() const 
{
    return width > 0 && height > 0 && bands > 0;
}

// 算术运算符
SatelliteImage SatelliteImage::operator+(const SatelliteImage& other) const
{
    SatelliteImage result(*this);
    result += other;
    return result;
}

SatelliteImage SatelliteImage::operator-(const SatelliteImage& other) const 
{
    SatelliteImage result(*this);
    result -= other;
    return result;
}

SatelliteImage SatelliteImage::operator*(double factor) const
{
    SatelliteImage result(*this);
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            result.data[i][j] = data[i][j] * factor;
    return result;
}

SatelliteImage SatelliteImage::operator/(double divisor) const 
{
    if (divisor == 0) throw runtime_error("Division by zero");
    SatelliteImage result(*this);
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            result.data[i][j] = data[i][j] / divisor;
    return result;
}

SatelliteImage& SatelliteImage::operator+=(const SatelliteImage& other) 
{
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            data[i][j] += other.data[i][j];
    return *this;
}

SatelliteImage& SatelliteImage::operator-=(const SatelliteImage& other)
{
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            data[i][j] -= other.data[i][j];
    return *this;
}

// 比较运算符
bool SatelliteImage::operator==(const SatelliteImage& other) const
{
    return width == other.width && height == other.height;
}

bool SatelliteImage::operator!=(const SatelliteImage& other) const 
{
    return !(*this == other);
}

// 下标运算符
std::vector<Pixel<double>>& SatelliteImage::operator[](int row) 
{
    return data[row];
}

const std::vector<Pixel<double>>& SatelliteImage::operator[](int row) const
{
    return data[row];
}

// 类型转换
SatelliteImage::operator std::string() const
{
    std::stringstream ss;
    ss << "SatelliteImage: " << getName() << " (" << width << "x" << height << ", " << bands << " bands)";
    return ss.str();
}

// 子图操作
SatelliteImage SatelliteImage::getSubImage(int x, int y, int w, int h) const
{
    SatelliteImage result(getId(), getName() + "_sub", getPath(), w, h, bands, sensorType);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            result.data[i][j] = data[y + i][x + j];
    return result;
}

// 波段操作
std::vector<double> SatelliteImage::getBandValues(int band) const
{
    vector<double> values;
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            values.push_back(data[i][j][band]);
    return values;
}

SatelliteImage SatelliteImage::extractBand(int band) const 
{
    SatelliteImage result(getId(), getName() + "_band", getPath(), width, height, 1, sensorType);
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            result.data[i][j][0] = data[i][j][band];
    return result;
}

// 遥感指数 
std::vector<std::vector<double>> SatelliteImage::calculateNDVI() const
{
    vector<vector<double>> ndvi(height, vector<double>(width, 0.0));
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            ndvi[i][j] = RemoteSensingAlgorithms::calculateNDVI(data[i][j][0], data[i][j][3]);
    return ndvi;
}

std::vector<std::vector<double>> SatelliteImage::calculateNDWI() const 
{
    vector<vector<double>> ndwi(height, vector<double>(width, 0.0));
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            ndwi[i][j] = RemoteSensingAlgorithms::calculateNDWI(data[i][j][1], data[i][j][3]);
    return ndwi;
}

std::vector<std::vector<double>> SatelliteImage::calculateSAVI(double L) const 
{
    vector<vector<double>> savi(height, vector<double>(width, 0.0));
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            savi[i][j] = RemoteSensingAlgorithms::calculateSAVI(data[i][j][0], data[i][j][3], L);
    return savi;
}

std::vector<std::vector<double>> SatelliteImage::calculateTemperature() const
{
    vector<vector<double>> temp(height, vector<double>(width, 0.0));
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            temp[i][j] = 273.15 + data[i][j][4] * 0.1;
    return temp;
}

// 影像统计
double SatelliteImage::getMeanValue() const 
{
    double sum = 0.0;
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            for (int b = 0; b < bands; ++b)
                sum += data[i][j][b];
    return sum / (width * height * bands);
}

double SatelliteImage::getStdDev() const
{
    double mean = getMeanValue();
    double sumSq = 0.0;
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            for (int b = 0; b < bands; ++b) 
            {
                double diff = data[i][j][b] - mean;
                sumSq += diff * diff;
            }
    return sqrt(sumSq / (width * height * bands));
}

double SatelliteImage::getMinValue() const
{
    double minVal = data[0][0][0];
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            for (int b = 0; b < bands; ++b)
                minVal = min(minVal, data[i][j][b]);
    return minVal;
}

double SatelliteImage::getMaxValue() const
{
    double maxVal = data[0][0][0];
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            for (int b = 0; b < bands; ++b)
                maxVal = max(maxVal, data[i][j][b]);
    return maxVal;
}

void SatelliteImage::printStatistics() const 
{
    cout << "Image Statistics:" << endl;
    cout << "Size: " << width << "x" << height << endl;
    cout << "Bands: " << bands << endl;
    cout << "Mean: " << getMeanValue() << endl;
    cout << "StdDev: " << getStdDev() << endl;
    cout << "Min: " << getMinValue() << endl;
    cout << "Max: " << getMaxValue() << endl;
}

// 影像处理
void SatelliteImage::applyGaussianBlur(double sigma) 
{
    int kernelSize = 3;
    vector<vector<double>> kernel(kernelSize, vector<double>(kernelSize, 0.0));
    double sum = 0.0;
    int center = kernelSize / 2;
    
    for (int i = 0; i < kernelSize; ++i)
        for (int j = 0; j < kernelSize; ++j)
        {
            double x = i - center;
            double y = j - center;
            kernel[i][j] = exp(-(x*x + y*y) / (2 * sigma * sigma));
            sum += kernel[i][j];
        }
    for (int i = 0; i < kernelSize; ++i)
        for (int j = 0; j < kernelSize; ++j)
            kernel[i][j] /= sum;
    
    vector<vector<vector<double>>> bandData(bands, vector<vector<double>>(height, vector<double>(width)));
    for (int b = 0; b < bands; ++b)
        for (int i = 0; i < height; ++i)
            for (int j = 0; j < width; ++j)
                bandData[b][i][j] = data[i][j][b];
    
    for (int b = 0; b < bands; ++b) {
        vector<vector<double>> blurred = RemoteSensingAlgorithms::convolve(bandData[b], kernel);
        for (int i = 0; i < height; ++i)
            for (int j = 0; j < width; ++j)
                data[i][j][b] = blurred[i][j];
    }
}

void SatelliteImage::applyMedianFilter(int kernelSize)
{
    int half = kernelSize / 2;
    SatelliteImage temp = *this;
    
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            for (int b = 0; b < bands; ++b) {
                vector<double> values;
                for (int ki = -half; ki <= half; ++ki)
                    for (int kj = -half; kj <= half; ++kj) {
                        int ni = i + ki;
                        int nj = j + kj;
                        if (ni >= 0 && ni < height && nj >= 0 && nj < width)
                            values.push_back(temp.data[ni][nj][b]);
                    }
                sort(values.begin(), values.end());
                data[i][j][b] = values[values.size() / 2];
            }
}

void SatelliteImage::normalize() 
{
    double minVal = getMinValue();
    double maxVal = getMaxValue();
    if (maxVal > minVal) {
        for (int i = 0; i < height; ++i)
            for (int j = 0; j < width; ++j)
                for (int b = 0; b < bands; ++b)
                    data[i][j][b] = (data[i][j][b] - minVal) / (maxVal - minVal);
    }
}

void SatelliteImage::resample(int newWidth, int newHeight)
{
    SatelliteImage temp = *this;
    width = newWidth;
    height = newHeight;
    data.resize(height, vector<Pixel<double>>(width));
    
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j) {
            double srcX = j * (temp.width - 1) / (double)(width - 1);
            double srcY = i * (temp.height - 1) / (double)(height - 1);
            int x1 = (int)srcX;
            int y1 = (int)srcY;
            int x2 = min(x1 + 1, temp.width - 1);
            int y2 = min(y1 + 1, temp.height - 1);
            double fx = srcX - x1;
            double fy = srcY - y1;
            
            for (int b = 0; b < bands; ++b) {
                double v1 = temp.data[y1][x1][b];
                double v2 = temp.data[y1][x2][b];
                double v3 = temp.data[y2][x1][b];
                double v4 = temp.data[y2][x2][b];
                double top = v1 + (v2 - v1) * fx;
                double bottom = v3 + (v4 - v3) * fx;
                data[i][j][b] = top + (bottom - top) * fy;
            }
        }
}

// 设置器
void SatelliteImage::setCloudCover(double cover) 
{
    if (cover >= 0 && cover <= 100) cloudCover = cover;
}

void SatelliteImage::setAcquisitionTime(double time) 
{
    acquisitionTime = time;
}

// 静态工厂方法
SatelliteImage SatelliteImage::createRandomImage(const std::string& id, int w, int h) 
{
    SatelliteImage result(id, "RandomImage", "temp", w, h, 5, "Random");
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0, 255);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            for (int b = 0; b < 5; ++b)
                result.data[i][j][b] = dis(gen);
    return result;
}

SatelliteImage SatelliteImage::createConstantImage(const std::string& id, int w, int h, const Pixel<double>& value) 
{
    SatelliteImage result(id, "ConstantImage", "temp", w, h, 5, "Constant");
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            result.data[i][j] = value;
    return result;
}

bool SatelliteImage::save(const std::string& filename) const
{
    ofstream file(filename, ios::binary);
    if (!file.is_open()) return false;
    file.write(reinterpret_cast<const char*>(&width), sizeof(int));
    file.write(reinterpret_cast<const char*>(&height), sizeof(int));
    file.write(reinterpret_cast<const char*>(&bands), sizeof(int));
    file.write(reinterpret_cast<const char*>(&cloudCover), sizeof(double));
    file.write(reinterpret_cast<const char*>(&acquisitionTime), sizeof(double));
    int len = sensorType.length();
    file.write(reinterpret_cast<const char*>(&len), sizeof(int));
    file.write(sensorType.c_str(), len);
    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            for (int b = 0; b < bands; ++b) {
                double val = data[i][j][b];
                file.write(reinterpret_cast<const char*>(&val), sizeof(double));
            }
    file.close();
    return true;
}

bool SatelliteImage::load(const std::string& filename)
{
    cout << "[DEBUG] load() called with filename: " << filename << endl;
    
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "[DEBUG] Failed to open file" << endl;
        return false;
    }
    cout << "[DEBUG] File opened successfully" << endl;
    
    int newWidth, newHeight, newBands;
    
    file.read(reinterpret_cast<char*>(&newWidth), sizeof(int));
    file.read(reinterpret_cast<char*>(&newHeight), sizeof(int));
    file.read(reinterpret_cast<char*>(&newBands), sizeof(int));
    
    cout << "[DEBUG] Read dimensions: " << newWidth << "x" << newHeight << ", bands: " << newBands << endl;
    
    if (newWidth <= 0 || newHeight <= 0 || newBands <= 0 || newBands > 5) 
    {
        cout << "[DEBUG] Invalid dimensions" << endl;
        file.close();
        return false;
    }
    
    file.read(reinterpret_cast<char*>(&cloudCover), sizeof(double));
    file.read(reinterpret_cast<char*>(&acquisitionTime), sizeof(double));
    cout << "[DEBUG] Read cloudCover and acquisitionTime" << endl;
    
    int len;
    file.read(reinterpret_cast<char*>(&len), sizeof(int));
    cout << "[DEBUG] String length: " << len << endl;
    
    if (len < 0 || len > 1000) 
    {
        cout << "[DEBUG] Invalid string length" << endl;
        file.close();
        return false;
    }
    
    vector<char> buf(len + 1);
    file.read(buf.data(), len);
    buf[len] = '\0';
    sensorType = buf.data();
    cout << "[DEBUG] Sensor type: " << sensorType << endl;
    
    width = newWidth;
    height = newHeight;
    bands = newBands;
    
    cout << "[DEBUG] Resizing data..." << endl;
    data.resize(height);
    for (int i = 0; i < height; ++i)
    {
        data[i].resize(width);
    }
    bandStatistics.resize(bands, 0.0);
    
    cout << "[DEBUG] Data resized to " << data.size() << "x" << data[0].size() << endl;
    
    cout << "[DEBUG] Reading pixel data..." << endl;
    int pixelsRead = 0;
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            for (int b = 0; b < bands; ++b) {
                double val;
                if (!file.read(reinterpret_cast<char*>(&val), sizeof(double))) {
                    cout << "[DEBUG] Failed to read pixel at (" << i << "," << j << "," << b << "), total read: " << pixelsRead << endl;
                    file.close();
                    return false;
                }
                data[i][j][b] = val;
                pixelsRead++;
            }
        }
        if (i % 10 == 0) {
            cout << "[DEBUG] Completed row " << i << endl;
        }
    }
    cout << "[DEBUG] Total pixels read: " << pixelsRead << endl;
    
    cout << "[DEBUG] Load completed successfully" << endl;
    file.close();
    return true;
}

bool SatelliteImage::loadImage(const std::string& filename) 
{
    Mat img = imread(filename);
    if (img.empty()) return false;
    
    height = img.rows;
    width = img.cols;
    int imgChannels = img.channels();
    
    if (imgChannels < 1 || imgChannels > 3) {
        return false;
    }
    
    bands = min(imgChannels, 3);
    sensorType = "OpenCV";
    
    data.resize(height, vector<Pixel<double>>(width));
    bandStatistics.resize(bands, 0.0);
    
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            Vec3b pixel = img.at<Vec3b>(i, j);
            // OpenCV默认BGR格式，转换为RGB
            data[i][j][0] = pixel[2]; // R
            data[i][j][1] = pixel[1]; // G
            data[i][j][2] = pixel[0]; // B
        }
    }
    
    return true;
}

bool SatelliteImage::saveImage(const std::string& filename) const
{
    if (data.empty() || data[0].empty()) return false;
    
    int channels = min(bands, 3); // OpenCV最多支持3通道
    Mat img(height, width, CV_8UC(channels));
    
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            Vec3b pixel;
            // 转换为BGR格式
            pixel[2] = static_cast<uchar>(data[i][j][0]); // R
            pixel[1] = static_cast<uchar>(data[i][j][1]); // G
            pixel[0] = static_cast<uchar>(data[i][j][2]); // B
            img.at<Vec3b>(i, j) = pixel;
        }
    }
    
    return imwrite(filename, img);
}


