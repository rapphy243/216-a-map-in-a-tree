template <typename T>
class Node {
    private:
        T value;
        Node<T>* left;
        Node<T>* right;

    public:
        Node(T value) : value(value), left(nullptr), right(nullptr) {}

        T& getValue() {
            return value;
        }
        const T& getValue() const {
            return value;
        }
        void setValue(T val) {
            value = val;
        }
        Node<T>* getLeft() const {
            return left;
        }
        void setLeft(Node<T>* l) {
            left = l;
        }
        Node<T>* getRight() const {
            return right;
        }
        void setRight(Node<T>* r) {
            right = r;
        }
};

template <typename T>
class SplayTree {
    private:
        Node<T>* root;

        Node<T>* rotateRight(Node<T>* node) {
            Node<T>* left = node->getLeft();
            node->setLeft(left->getRight());
            left->setRight(node);
            return left;
        }

        Node<T>* rotateLeft(Node<T>* node) {
            Node<T>* right = node->getRight();
            node->setRight(right->getLeft());
            right->setLeft(node);
            return right;
        }

        Node<T>* splay(Node<T>* node, const T& value) {
            if (node == nullptr || node->getValue() == value) {
                return node;
            }

            if (value < node->getValue()) {
                Node<T>* left = node->getLeft();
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

            Node<T>* right = node->getRight();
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

        void insert(const T& value) {
            if (root == nullptr) {
                root = new Node<T>(value);
                return;
            }

            root = splay(root, value);
            if (root->getValue() == value) {
                return;
            }

            Node<T>* node = new Node<T>(value);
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

        bool contains(const T& value) {
            root = splay(root, value);
            return root != nullptr && root->getValue() == value;
        }

        T* find(const T& value) {
            root = splay(root, value);
            if (root == nullptr || !(root->getValue() == value)) {
                return nullptr;
            }
            return &root->getValue();
        }

        bool remove(const T& value) {
            if (root == nullptr) {
                return false;
            }

            root = splay(root, value);
            if (!(root->getValue() == value)) {
                return false;
            }

            Node<T>* right = root->getRight();
            if (root->getLeft() == nullptr) {
                root = right;
            } else {
                root = splay(root->getLeft(), value);
                root->setRight(right);
            }
            return true;
        }
};
