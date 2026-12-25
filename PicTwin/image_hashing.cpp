//#include "DHash.h"

#include <iomanip>
#include <sstream>
#include <opencv2/imgcodecs.hpp>
#include <string>
#include <opencv2/imgproc.hpp>

bool computeDHash(const cv::Mat& image, uint64_t& outHash) {
    if (image.empty()) {
        return false;
    }
    cv::Mat gray;
    if (image.channels() == 1) {
        gray = image;
    }
    else if (image.channels() == 4) {
        cv::cvtColor(image, gray, cv::COLOR_BGRA2GRAY);
    }
    else {
        cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    }
    cv::Mat resized;
    cv::resize(gray, resized, cv::Size(9, 8), 0.0, 0.0, cv::INTER_AREA);

    
    uint64_t hash = 0;
    int bitIndex = 0;

    for (int row = 0; row < 8; ++row) {
        const uchar* rowPtr = resized.ptr<uchar>(row); 
        for (int col = 0; col < 8; ++col) {
            if (rowPtr[col] < rowPtr[col + 1]) {
                hash |= (1ULL << bitIndex);
            }
            ++bitIndex;
        }
    }

    outHash = hash;
    return true;
}

bool computeDHashFromPath(const std::string &filePath, uint64_t& outHash) {
    const cv::Mat image = cv::imread(filePath, cv::IMREAD_UNCHANGED);
    return computeDHash(image, outHash);
}

int hammingDistance64(uint64_t hashA, uint64_t hashB) {
    uint64_t x = hashA ^ hashB;
    int distance = 0;
    while (x != 0ULL) {
        x &= (x - 1ULL);
        ++distance;
    }
    return distance;
}

