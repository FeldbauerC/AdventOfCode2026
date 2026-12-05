#include <fstream>
#include <iostream>
#include <vector>

#define TREE '#'
#define GROUND '.'

std::vector<int> findTreesInLine(std::string const &line, size_t pos = 0);
bool isGridAligned(std::vector<std::string> const &map, size_t lineNr,
                   size_t pos1, size_t pos2);

// main
int main() {
  std::ifstream input("input");
  // std::ifstream input("testinput");
  size_t cntArtificial{0};
  // read in map
  std::vector<std::string> map;
  std::string line;
  while (input >> line) {
    map.push_back(line);
  }

  for (size_t lineNr{0}; lineNr < (map.size() - 1); lineNr++) {
    std::vector<int> trees{findTreesInLine(map[lineNr])};
    if (trees.empty())
      continue;
    for (size_t leftCorner{0}; leftCorner < trees.size() - 1; leftCorner++) {
      for (size_t rightCorner{leftCorner + 1}; rightCorner < trees.size();
           rightCorner++) {
        if (isGridAligned(map, lineNr, trees[leftCorner], trees[rightCorner]))
          cntArtificial++;
      }
    }
  }
  std::cout << "found " << cntArtificial << " squares" << std::endl;
  return 0;
}

std::vector<int> findTreesInLine(std::string const &line, size_t pos) {
  std::vector<int> positions;
  for (size_t idx{pos}; idx < line.size(); ++idx)
    if (line[idx] == TREE)
      positions.push_back(idx);

  return positions;
}

bool isGridAligned(std::vector<std::string> const &map, size_t lineNr,
                   size_t pos1, size_t pos2) {
  // check if line is valid
  if (lineNr >= map.size())
    return false;

  // check if positions are valid
  if (pos1 >= map[lineNr].size() || pos2 >= map[lineNr].size())
    return false;

  // check  if positions are trees
  if (map[lineNr][pos1] != TREE || map[lineNr][pos2] != TREE)
    return false;

  size_t distance{(pos2 - pos1) >= 0 ? (pos2 - pos1) : (pos1 - pos2)};
  size_t lineNr2{lineNr + distance};

  // check if calculated linenr is valid
  if (lineNr2 >= map.size())
    return false;
  return (map[lineNr2][pos1] == TREE && map[lineNr2][pos2] == TREE);
}