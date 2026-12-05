#include <fstream>
#include <iostream>
#include <list>
#include <map>

// main
int main() {
  std::ifstream input("input");
  //   std::ifstream input("testinput");

  std::map<int, int> id_list;
  int id;
  while (input >> id) {
    if (id_list.find(id) == id_list.end())
      id_list.emplace(std::make_pair(id, 0));
    id_list[id]++;
  }

  std::list<int> top_ids;
  for (auto elem : id_list) {
    if (top_ids.empty())
      top_ids.push_back(elem.first);
    else {
      if (id_list[top_ids.front()] <= elem.second) {
        top_ids.push_front(elem.first);
      } else {
        auto it = top_ids.begin();
        while (it != top_ids.end() && id_list[*it] > elem.second)
          ++it;
        if (it == top_ids.end())
          top_ids.push_back(elem.first);
        else
          top_ids.insert(it, elem.first);
      }
    }
  }
  int product_top = 1;
  for (int i{0}; i < 3; i++) {
    product_top *= top_ids.front();
    top_ids.pop_front();
  }

  int product_least = 1;
  for (int i{0}; i < 3; i++) {
    product_least *= top_ids.back();
    top_ids.pop_back();
  }
  std::cout << "result (top three) = " << product_top << std::endl;
  std::cout << "result (least three) = " << product_least << std::endl;

  return 0;
}