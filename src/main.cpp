#include <QApplication>
#include <QLabel>
#include <fstream>
#include <iostream>
#include <vector>

#include "JsonService/JsonService.hpp"

int main(int argc, char *argv[]) {
  // const std::string filename = "test.json";
  // std::ifstream file("test.json", std::ios::binary | std::ios::ate);
  // if (!file) {
  //   std::cerr << "Cannot open file\n";
  //   return 1;
  // }
  //
  // size_t filesize = file.tellg();
  // file.seekg(0);
  //
  // std::vector<char> buffer(filesize);
  // file.read(buffer.data(), filesize);
  //
  // const char *data = buffer.data();
  //
  // auto json_service = JsonService();
  // auto jsonSizeTopLevel = json_service.count_top_level_elements(data,
  // filesize);
  //
  // auto jsonSize = json_service.count_total_size(filename);
  //
  // std::cout << "\n" << "top level" << jsonSizeTopLevel << "\n";
  // std::cout << "jsonSize" << jsonSize << "\n";
  //
  QApplication app(argc, argv);
  QLabel label("Hello, World!");
  label.resize(200, 50);
  label.show();

  return app.exec();
}
