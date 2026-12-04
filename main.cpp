#include <iostream>
#include "src/treeMap.hpp"

int main() {
  TreeMap map;
 
  // Insert a number of key-value pairs into the tree map
  map.insert("keyOne", "valueOne");
  map.insert("keyTwo", "valueTwo");
  map.insert("keyThree", "valueThree");
 
  // Prints out valueOne
  std::cout << map.get("keyOne") << std::endl;
 
  // Prints out valueThree
  std::cout << map.get("keyThree") << std::endl;

  // Prints out an empty string or some default value of your choice
  std::cout << map.get("keyDoesNotExist") << std::endl;

  // Deletes the key-value pair from the tree map
  std::cout << map.remove("keyOne") << std::endl;
}
