#include <Eigen/Dense>
#include <iostream>
#include <jpeglib.h>
#include <png.h>

using Eigen::MatrixXd;
using Eigen::VectorXd;
class ImageIOManager {
  std::string readpath_;
  std::string savepath_;
  std::vector<int8_t> data_;

public:
  std::vector<int8_t> data() { return data_; }
  ImageIOManager(std::string readpath, std::string savepath)
      : readpath_(readpath), savepath_(savepath) {}

  void readImages() {
    std::ifstream ifile();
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

  VectorXd v(IMAGE_HEIGHT * IMAGE_HEIGHT);
  v += VectorXd::Constant(IMAGE_HEIGHT * IMAGE_HEIGHT, 5);
  std::cout << "m =\n" << v << std::endl;
  Layer linear1(IMAGE_HEIGHT * IMAGE_WIDTH, 6);
  std::cout << "weight =\n" << linear1.weight() << std::endl;
  std::cout << "res =\n" << linear1.forward(v) << std::endl;
}
