#include <string>

#include "bst.hpp"
#include "pair.hpp"

class TreeMap {
    private:
        SplayTree<Pair> tree;

    public:
        TreeMap() : tree() {}

        void insert(std::string key, std::string value) {
            Pair pair(key, value);
            tree.insert(pair);
        }

        std::string get(std::string key) {
            Pair *pair = tree.find(Pair(key, ""));
            if (pair == nullptr) {
                return "";
            }
            return pair->getValue();
        }
        
        bool remove(std::string key) {
            return tree.remove(Pair(key, ""));
        }
};
