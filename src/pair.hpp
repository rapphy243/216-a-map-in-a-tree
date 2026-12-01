#include <string>

class Pair {
    private:
        std::string key;
        std::string value;

    public:
        Pair(std::string key, std::string value) : key(key), value(value) {}

        std::string getKey() const {
            return key;
        }

        void setKey(std::string newKey) {
            key = newKey;
        }

        std::string getValue() const {
            return value;
        }

        void setValue(std::string newValue) {
            value = newValue;
        }

        bool operator>(const Pair& other) const {
            return key > other.key;
        }

        bool operator<(const Pair& other) const {
            return key < other.key;
        }

        bool operator>=(const Pair& other) const {
            return key >= other.key;
        }

        bool operator<=(const Pair& other) const {
            return key <= other.key;
        }

        bool operator==(const Pair& other) const {
            return key == other.key;
        }
};


