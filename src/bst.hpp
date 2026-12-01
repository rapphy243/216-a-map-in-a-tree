class Node {
    private:
        int value;
        Node *left;
        Node *right;

    public:
        Node(int value) : value(value), left(nullptr), right(nullptr) {}

        int getValue() const {
            return value;
        }
        void setValue(int val) {
            value = val;
        }
        Node* getLeft() const {
            return left;
        }
        void setLeft(Node* l) {
            left = l;
        }
        Node* getRight() const {
            return right;
        }
        void setRight(Node* r) {
            right = r;
        }
};

class BinarySearchTree {
    private:
        Node* root;

        Node* insert(Node* node, int value) {
            if (node == nullptr) {
                return new Node(value);
            }

            if (value < node->getValue()) {
                node->setLeft(insert(node->getLeft(), value));
            } else if (value > node->getValue()) {
                node->setRight(insert(node->getRight(), value));
            }
            return node;
        }

        bool contains(const Node* node, int value) const {
            if (node == nullptr) {
                return false;
            }

            if (value == node->getValue()) {
                return true;
            }
            if (value < node->getValue()) {
                return contains(node->getLeft(), value);
            }
            return contains(node->getRight(), value);
        }

        Node* remove(Node* node, int value, bool& removed) {
            if (node == nullptr) {
                return nullptr;
            }

            if (value < node->getValue()) {
                node->setLeft(remove(node->getLeft(), value, removed));
                return node;
            }
            if (value > node->getValue()) {
                node->setRight(remove(node->getRight(), value, removed));
                return node;
            }

            removed = true;
            if (node->getLeft() == nullptr || node->getRight() == nullptr) {
                Node* child;
                if (node->getLeft() == nullptr) {
                    child = node->getRight();
                } else {
                    child = node->getLeft();
                }
                return child;
            }

            Node* next = node->getRight();
            while (next->getLeft() != nullptr) {
                next = next->getLeft();
            }
            node->setValue(next->getValue());
            node->setRight(remove(node->getRight(), next->getValue(), removed));
            return node;
        }

    public:
        BinarySearchTree() : root(nullptr) {}

        void insert(int value) {
            root = insert(root, value);
        }

        bool contains(int value) const {
            return contains(root, value);
        }

        bool remove(int value) {
            bool removed = false;
            root = remove(root, value, removed);
            return removed;
        }
};
