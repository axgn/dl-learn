#include <Eigen/Dense>
#include <filesystem>
#include <iostream>
#include <jpeglib.h>
#include <png.h>

namespace fs = std::filesystem;

using Eigen::MatrixXd;
using Eigen::VectorXd;
class ImageIOManager {
  fs::path readpath_;
  fs::path savepath_;
  std::vector<std::vector<int8_t>> data_;
  std::vector<fs::path> readpaths_;

public:
  std::vector<std::vector<int8_t>> data() { return data_; }
  ImageIOManager(std::string readpath, std::string savepath)
      : readpath_(readpath), savepath_(savepath) {}

  void readImages() {
    for (const auto &entry : fs::directory_iterator(readpath_)) {
      readpaths_.push_back((fs::path)entry);
      std::cout << readpaths_.back();
    }
  }
  void saveImages() {}
};

class Layer {
  int input;
  int output;
  MatrixXd weight_;

public:
  MatrixXd weight() { return weight_; }
  void set_weight(MatrixXd &weight) { weight_ = weight; };
  Layer(int input, int output) : weight_(MatrixXd::Random(output, input)) {
    this->input = input;
    this->output = output;
  }
  VectorXd forward(const VectorXd &inputVal) {
    VectorXd res = weight_ * inputVal;
    return res;
  }
};

constexpr int IMAGE_HEIGHT = 2;
constexpr int IMAGE_WIDTH = 2;

int main(int, char **) {
  ImageIOManager imgMana("test", "test2");
  imgMana.readImages();
  VectorXd v(IMAGE_HEIGHT * IMAGE_HEIGHT);
  v += VectorXd::Constant(IMAGE_HEIGHT * IMAGE_HEIGHT, 5);
  std::cout << "m =\n" << v << std::endl;
  Layer linear1(IMAGE_HEIGHT * IMAGE_WIDTH, 6);
  std::cout << "weight =\n" << linear1.weight() << std::endl;
  std::cout << "res =\n" << linear1.forward(v) << std::endl;
}
