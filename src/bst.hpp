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

class SplayTree {
    private:
        Node* root;

        Node* rotateRight(Node* node) {
            Node* left = node->getLeft();
            node->setLeft(left->getRight());
            left->setRight(node);
            return left;
        }

        Node* rotateLeft(Node* node) {
            Node* right = node->getRight();
            node->setRight(right->getLeft());
            right->setLeft(node);
            return right;
        }

        Node* splay(Node* node, int value) {
            if (node == nullptr || node->getValue() == value) {
                return node;
            }

            if (value < node->getValue()) {
                Node* left = node->getLeft();
                if (left == nullptr) {
                    return node;
                }

                if (value < left->getValue()) {
                    left->setLeft(splay(left->getLeft(), value));
                    node = rotateRight(node);
                } else if (value > left->getValue()) {
                    left->setRight(splay(left->getRight(), value));
                    if (left->getRight() != nullptr) {
                        node->setLeft(rotateLeft(left));
                    }
                }

                if (node->getLeft() == nullptr) {
                    return node;
                }
                return rotateRight(node);
            }

            Node* right = node->getRight();
            if (right == nullptr) {
                return node;
            }

            if (value > right->getValue()) {
                right->setRight(splay(right->getRight(), value));
                node = rotateLeft(node);
            } else if (value < right->getValue()) {
                right->setLeft(splay(right->getLeft(), value));
                if (right->getLeft() != nullptr) {
                    node->setRight(rotateRight(right));
                }
            }

            if (node->getRight() == nullptr) {
                return node;
            }
            return rotateLeft(node);
        }

    public:
        SplayTree() : root(nullptr) {}

        void insert(int value) {
            if (root == nullptr) {
                root = new Node(value);
                return;
            }

            root = splay(root, value);
            if (root->getValue() == value) {
                return;
            }

            Node* node = new Node(value);
            if (value < root->getValue()) {
                node->setLeft(root->getLeft());
                node->setRight(root);
                root->setLeft(nullptr);
            } else {
                node->setRight(root->getRight());
                node->setLeft(root);
                root->setRight(nullptr);
            }
            root = node;
        }

        bool contains(int value) {
            root = splay(root, value);
            return root != nullptr && root->getValue() == value;
        }

        bool remove(int value) {
            if (root == nullptr) {
                return false;
            }

            root = splay(root, value);
            if (root->getValue() != value) {
                return false;
            }

            Node* right = root->getRight();
            if (root->getLeft() == nullptr) {
                root = right;
            } else {
                root = splay(root->getLeft(), value);
                root->setRight(right);
            }
            return true;
        }
};
