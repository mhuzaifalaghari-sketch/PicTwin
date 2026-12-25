#ifndef IMAGE_HASHING_H
#define IMAGE_HASHING_H
#include <cstdint>
#include <string>
#include <opencv2/core.hpp>


bool computeDHash(const cv::Mat& image, uint64_t& outHash);


bool computeDHashFromPath(const std::string &filePath, uint64_t& outHash);


int hammingDistance64(uint64_t hashA, uint64_t hashB);




#endif