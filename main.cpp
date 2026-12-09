#define _CRT_SECURE_NO_WARNINGS
#include "SatelliteImage.h"
#include "PointCloudData.h"
#include "DataExporter.h"
#include <iostream>
#include <vector>
#include <string>
#include <direct.h>

using namespace std;

void testKeyframes()
{
    cout << "\n=== Test 1: Process Keyframe Images ===" << endl;

    cout << "Step 1: Test serialization with small random image first..." << endl;
    SatelliteImage smallImg = SatelliteImage::createRandomImage("small_test", 64, 64);
    cout << "Created small image: " << smallImg.getWidth() << "x" << smallImg.getHeight() << ", bands: " << smallImg.getBands() << endl;
    
    smallImg.save("./output/small_test.dat");
    cout << "Small image saved to file" << endl;
    
    SatelliteImage smallImg2 = SatelliteImage::createRandomImage("small_test2", 32, 32);
    if (smallImg2.load("./output/small_test.dat")) {
        cout << "Small image loaded successfully: " << smallImg2.getWidth() << "x" << smallImg2.getHeight() << endl;
    } else {
        cout << "Failed to load small image!" << endl;
        return;
    }

    string testImage = "./Keyframes/djifly_20260214_112854/1773454567033_00000001.jpg";
    cout << "\nStep 2: Test with real keyframe image: " << testImage << endl;

    SatelliteImage img = SatelliteImage::createRandomImage("keyframe_001", 1920, 1080);
    if (img.loadImage(testImage))
    {
        cout << "Image loaded successfully!" << endl;
        cout << "Image info:" << endl;
        cout << "  Width: " << img.getWidth() << endl;
        cout << "  Height: " << img.getHeight() << endl;
        cout << "  Bands: " << img.getBands() << endl;

        img.saveImage("./output/processed_keyframe.jpg");
        cout << "Processed image saved: ./output/processed_keyframe.jpg" << endl;

    }
    else
    {
        cout << "Failed to load image" << endl;
    }
}

void testSparseModel()
{
    cout << "\n=== Test 2: Process Sparse Model ===" << endl;

    PointCloudData sparseCloud("sparse_001", "sfm_sparse", "./SparseModel");

    cout << "Generating simulated sparse feature points..." << endl;
    for (int i = 0; i < 200; i++)
    {
        Point3D point(
            (rand() % 2000 - 1000) / 100.0,
            (rand() % 2000 - 1000) / 100.0,
            rand() % 300 / 100.0,
            rand() % 100 / 100.0,
            1
        );
        sparseCloud.addPoint(point);
    }

    cout << "Sparse model info:" << endl;
    cout << "  Feature points: " << sparseCloud.getPointCount() << endl;
    cout << "  Bounding box: X[" << sparseCloud.getMinX() << "," << sparseCloud.getMaxX() << "]" << endl;
    cout << "                Y[" << sparseCloud.getMinY() << "," << sparseCloud.getMaxY() << "]" << endl;
    cout << "                Z[" << sparseCloud.getMinZ() << "," << sparseCloud.getMaxZ() << "]" << endl;

    sparseCloud.exportData("txt");
    sparseCloud.exportData("csv");
    cout << "Sparse model exported to TXT and CSV" << endl;

    sparseCloud.save("./output/sparse_model.dat");
    cout << "Sparse model serialized" << endl;

    PointCloudData loadedSparse("sparse_002", "loaded_sparse", "./output");
    loadedSparse.load("./output/sparse_model.dat");
    cout << "Loaded sparse model from file, points: " << loadedSparse.getPointCount() << endl;
}

void testDenseModel()
{
    cout << "\n=== Test 3: Process Dense Model ===" << endl;

    cout << "Dense model directory: ./DenseModel/scene_dense_mesh.ply" << endl;
    cout << "(Currently only supports simulated data, PLY parsing pending)" << endl;

    PointCloudData denseCloud("dense_001", "scene_dense", "./DenseModel");

    cout << "Generating simulated dense point cloud..." << endl;
    for (int i = 0; i < 5000; i++)
    {
        Point3D point(
            (rand() % 2000 - 1000) / 100.0,
            (rand() % 2000 - 1000) / 100.0,
            rand() % 500 / 100.0,
            rand() % 100 / 100.0,
            2
        );
        denseCloud.addPoint(point);
    }

    cout << "Dense model info:" << endl;
    cout << "  Points: " << denseCloud.getPointCount() << endl;
    cout << "  Average height: " << denseCloud.getAverageHeight() << endl;
    cout << "  Height range: " << denseCloud.getHeightRange() << endl;
    cout << "  Bounding box: X[" << denseCloud.getMinX() << "," << denseCloud.getMaxX() << "]" << endl;
    cout << "                Y[" << denseCloud.getMinY() << "," << denseCloud.getMaxY() << "]" << endl;
    cout << "                Z[" << denseCloud.getMinZ() << "," << denseCloud.getMaxZ() << "]" << endl;

    PointCloudData filtered = denseCloud.voxelFilter(0.2);
    cout << "Voxel filtered points: " << filtered.getPointCount() << endl;

    denseCloud.exportData("csv");
    denseCloud.exportData("json");
    cout << "Dense model exported to CSV and JSON" << endl;

    denseCloud.save("./output/dense_model.dat");
    cout << "Dense model serialized" << endl;
}

void testDataExporter()
{
    cout << "\n=== Test 4: Data Exporter ===" << endl;

    SatelliteImage img = SatelliteImage::createRandomImage("img_export", 640, 480);

    PointCloudData cloud("cloud_export", "cloud_test", "./output");
    cloud.addPoint(Point3D(1.0, 2.0, 3.0));
    cloud.addPoint(Point3D(4.0, 5.0, 6.0));
    cloud.addPoint(Point3D(7.0, 8.0, 9.0));

    DataExporter exporter("./output");

    exporter.saveObject(img, "satellite_image.dat");
    exporter.saveObject(cloud, "point_cloud.dat");
    cout << "Objects saved using DataExporter" << endl;

    vector<DataObject*> dataList = { &img, &cloud };
    int success = exporter.batchExport(dataList, "csv");
    cout << "Batch export success: " << success << " files" << endl;

    exporter.printExportStats();
}

int main()
{
    cout << "=== Remote Sensing Data Processing System Test ===" << endl;

    _mkdir("output");

    testKeyframes();
    testSparseModel();
    testDenseModel();
    testDataExporter();

    cout << "\n=== All tests completed ===" << endl;
    return 0;
}