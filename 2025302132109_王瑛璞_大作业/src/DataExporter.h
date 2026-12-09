#ifndef DATAEXPORTER_H
#define DATAEXPORTER_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "DataObject.h"

class DataExporter
{
private:
    std::string exportPath;
    int exportCount;

    void saveExportStats() const;
    void loadExportStats();

public:
    DataExporter(const std::string& path);
    ~DataExporter();

    friend bool exportToCSV(const DataObject& data, const std::string& filename);
    friend bool exportToJSON(const DataObject& data, const std::string& filename);

    template<typename T>
    int batchExport(const std::vector<T*>& dataList, const std::string& format)
    {
        int successCount = 0;
        for (size_t i = 0; i < dataList.size(); ++i)
        {
            std::string filename;
            if (format == "csv")
            {
                filename = exportPath + "/data_" + std::to_string(exportCount + i + 1) + ".csv";
                if (exportToCSV(*dataList[i], filename))
                {
                    successCount++;
                }
            }
            else if (format == "json")
            {
                filename = exportPath + "/data_" + std::to_string(exportCount + i + 1) + ".json";
                if (exportToJSON(*dataList[i], filename))
                {
                    successCount++;
                }
            }
        }
        exportCount += successCount;
        saveExportStats();
        return successCount;
    }

    void printExportStats() const;

    bool saveObject(const DataObject& obj, const std::string& filename) const;
    bool loadObject(DataObject& obj, const std::string& filename) const;
};

inline bool exportToCSV(const DataObject& data, const std::string& filename)
{
    std::ofstream csvFile(filename);
    if (!csvFile.is_open())
    {
        return false;
    }
    csvFile << "ID,Name,Path,Size" << std::endl;
    csvFile << data.getId() << ","
        << data.getName() << ","
        << data.getPath() << ","
        << data.getSize() << std::endl;
    csvFile.close();
    return true;
}

inline bool exportToJSON(const DataObject& data, const std::string& filename)
{
    std::ofstream jsonFile(filename);
    if (!jsonFile.is_open())
    {
        return false;
    }
    jsonFile << "{" << std::endl;
    jsonFile << "  \"id\": \"" << data.getId() << "\"," << std::endl;
    jsonFile << "  \"name\": \"" << data.getName() << "\"," << std::endl;
    jsonFile << "  \"path\": \"" << data.getPath() << "\"," << std::endl;
    jsonFile << "  \"size\": " << data.getSize() << std::endl;
    jsonFile << "}" << std::endl;
    jsonFile.close();
    return true;
}

inline DataExporter::DataExporter(const std::string& path) : exportPath(path), exportCount(0)
{
    loadExportStats();
}

inline DataExporter::~DataExporter()
{
    saveExportStats();
}

inline void DataExporter::saveExportStats() const
{
    std::ofstream statsFile(exportPath + "/export_stats.txt");
    if (statsFile.is_open())
    {
        statsFile << "Export Count: " << exportCount << std::endl;
        statsFile << "Export Path: " << exportPath << std::endl;
        statsFile.close();
    }
}

inline void DataExporter::loadExportStats()
{
    std::ifstream statsFile(exportPath + "/export_stats.txt");
    if (statsFile.is_open())
    {
        std::string line;
        while (std::getline(statsFile, line))
        {
            if (line.substr(0, 13) == "Export Count: ")
            {
                exportCount = std::stoi(line.substr(13));
            }
        }
        statsFile.close();
    }
}

inline void DataExporter::printExportStats() const
{
    std::cout << "Export Statistics:" << std::endl;
    std::cout << "Export Path: " << exportPath << std::endl;
    std::cout << "Total Exports: " << exportCount << std::endl;
}

inline bool DataExporter::saveObject(const DataObject& obj, const std::string& filename) const
{
    return obj.save(filename);
}

inline bool DataExporter::loadObject(DataObject& obj, const std::string& filename) const
{
    return obj.load(filename);
}

#endif