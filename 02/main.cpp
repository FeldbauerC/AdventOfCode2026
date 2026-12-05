#include <fstream>
#include <iostream>
#include <string>

// main
int main() {
  std::ifstream input("input");
  std::string pathway = "roygbvroygbv";
  // std::string robotprogramm = "vvvvvv"; // 35
  // std::string robotprogramm = "obbvb"; // 16
  // std::string robotprogramm = "roygbv"; // 11
  // std::string robotprogramm = "vbgyor"; // 30
  std::string robotprogramm;
  input >> robotprogramm;
  int distance = 0;
  int idx = 0;

  for (int i{0}; i < robotprogramm.size(); i++) {
    int foundAt = pathway.find_first_of(robotprogramm[i], idx + 1);
    distance += foundAt - idx;
    idx = foundAt % 6; // reset to relative index
  }

  std::cout << "distance traveled = " << distance << std::endl;

  return 0;
}