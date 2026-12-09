#ifndef PIXEL_H
#define PIXEL_H

#include <iostream>
#include <string>
#include <cmath>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <vector>
#include "Algorithms.h"

template<typename T>
class Pixel
{
private:
    T red, green, blue, nir;
    T thermal;
    double timestamp;
    mutable int accessCount;

public:
    Pixel(T r = 0, T g = 0, T b = 0, T n = 0, T t = 0, double ts = 0)
        : red(r), green(g), blue(b), nir(n), thermal(t), timestamp(ts), accessCount(0)
    {
    }

    Pixel(const Pixel<T>& other)
        : red(other.red), green(other.green), blue(other.blue),
          nir(other.nir), thermal(other.thermal), timestamp(other.timestamp), accessCount(0)
    {
    }

    ~Pixel()
    {
    }

    Pixel<T>& operator=(const Pixel<T>& other)
    {
        if (this != &other)
        {
            red = other.red;
            green = other.green;
            blue = other.blue;
            nir = other.nir;
            thermal = other.thermal;
            timestamp = other.timestamp;
            accessCount = other.accessCount;
        }
        return *this;
    }

    Pixel<T> operator+(const Pixel<T>& other) const
    {
        Pixel<T> result;
        result.red = this->red + other.red;
        result.green = this->green + other.green;
        result.blue = this->blue + other.blue;
        result.nir = this->nir + other.nir;
        result.thermal = this->thermal + other.thermal;
        result.timestamp = this->timestamp;
        return result;
    }

    Pixel<T> operator-(const Pixel<T>& other) const
    {
        Pixel<T> result;
        result.red = this->red - other.red;
        result.green = this->green - other.green;
        result.blue = this->blue - other.blue;
        result.nir = this->nir - other.nir;
        result.thermal = this->thermal - other.thermal;
        result.timestamp = this->timestamp;
        return result;
    }

    Pixel<T> operator*(T factor) const
    {
        Pixel<T> result;
        result.red = this->red * factor;
        result.green = this->green * factor;
        result.blue = this->blue * factor;
        result.nir = this->nir * factor;
        result.thermal = this->thermal * factor;
        result.timestamp = this->timestamp;
        return result;
    }

    Pixel<T> operator/(T divisor) const
    {
        if (divisor == 0)
        {
            throw std::runtime_error("Division by zero!");
        }
        Pixel<T> result;
        result.red = this->red / divisor;
        result.green = this->green / divisor;
        result.blue = this->blue / divisor;
        result.nir = this->nir / divisor;
        result.thermal = this->thermal / divisor;
        result.timestamp = this->timestamp;
        return result;
    }

    Pixel<T>& operator+=(const Pixel<T>& other)
    {
        this->red += other.red;
        this->green += other.green;
        this->blue += other.blue;
        this->nir += other.nir;
        this->thermal += other.thermal;
        return *this;
    }

    Pixel<T>& operator-=(const Pixel<T>& other)
    {
        this->red -= other.red;
        this->green -= other.green;
        this->blue -= other.blue;
        this->nir -= other.nir;
        this->thermal -= other.thermal;
        return *this;
    }

    bool operator==(const Pixel<T>& other) const
    {
        return (red == other.red &&
            green == other.green &&
            blue == other.blue &&
            nir == other.nir &&
            thermal == other.thermal &&
            timestamp == other.timestamp);
    }

    bool operator!=(const Pixel<T>& other) const
    {
        return !(*this == other);
    }

    operator std::string() const
    {
        std::stringstream ss;
        ss << "Pixel(R:" << red << ", G:" << green << ", B:" << blue
            << ", NIR:" << nir << ", Thermal:" << thermal
            << ", Time:" << timestamp << ")";
        return ss.str();
    }

    T& operator[](int band)
    {
        accessCount++;
        switch (band)
        {
        case 0: return red;
        case 1: return green;
        case 2: return blue;
        case 3: return nir;
        case 4: return thermal;
        default: throw std::out_of_range("Band is out of range!");
        }
    }

    const T& operator[](int band) const
    {
        accessCount++;
        switch (band)
        {
        case 0: return red;
        case 1: return green;
        case 2: return blue;
        case 3: return nir;
        case 4: return thermal;
        default: throw std::out_of_range("Band is out of range!");
        }
    }

    friend std::ostream& operator<<(std::ostream& os, const Pixel<T>& pixel)
    {
        os << "R:" << pixel.red << " G:" << pixel.green
            << " B:" << pixel.blue << " NIR:" << pixel.nir
            << " Thermal:" << pixel.thermal;
        return os;
    }

    double getNDVI() const
    {
        accessCount++;
        return RemoteSensingAlgorithms::calculateNDVI(red, nir);
    }

    double getNDWI() const
    {
        accessCount++;
        return RemoteSensingAlgorithms::calculateNDWI(green, nir);
    }

    double getSAVI() const
    {
        accessCount++;
        return RemoteSensingAlgorithms::calculateSAVI(red, nir, 0.5);
    }

    double getBrightness() const
    {
        accessCount++;
        return (static_cast<double>(red) + green + blue + nir) / 4.0;
    }

    double getTemperature() const
    {
        accessCount++;
        return 273.15 + static_cast<double>(thermal) * 0.1;
    }

    T getRed() const { accessCount++; return red; }
    T getGreen() const { accessCount++; return green; }
    T getBlue() const { accessCount++; return blue; }
    T getNir() const { accessCount++; return nir; }
    T getThermal() const { accessCount++; return thermal; }
    int getAccessCount() const { return accessCount; }

    void setRed(T r) { red = r; }
    void setGreen(T g) { green = g; }
    void setBlue(T b) { blue = b; }
    void setNir(T n) { nir = n; }
    void setThermal(T t) { thermal = t; }
};

#endif