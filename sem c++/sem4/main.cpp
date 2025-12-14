#include <iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>

template <typename T>
class Stack {
public:
    void push(const T& x) { data_.push_back(x); }
    void pop() {
        if (data_.empty()) throw std::out_of_range("empty");
        data_.pop_back();
    }
    T& top() {
        if (data_.empty()) throw std::out_of_range("empty");
        return data_.back();
    }
    bool empty() const { return data_.empty(); }
private:
    std::vector<T> data_;
};

template <typename T>
class Queue {
public:
    Queue(size_t cap = 8) : buf_(cap), head_(0), tail_(0), sz_(0) {}
    void enqueue(const T& x) {
        if (sz_ == buf_.size()) grow();
        buf_[tail_] = x;
        tail_ = (tail_ + 1) % buf_.size();
        sz_++;
    }
    void dequeue() {
        if (sz_ == 0) throw std::out_of_range("empty");
        head_ = (head_ + 1) % buf_.size();
        sz_--;
    }
    T& front() {
        if (sz_ == 0) throw std::out_of_range("empty");
        return buf_[head_];
    }
private:
    void grow() {
        std::vector<T> nb(buf_.size() * 2);
        for (size_t i = 0; i < sz_; i++)
            nb[i] = buf_[(head_ + i) % buf_.size()];
        buf_.swap(nb);
        head_ = 0;
        tail_ = sz_;
    }
    std::vector<T> buf_;
    size_t head_, tail_, sz_;
};

class RBTree {
public:
    RBTree() {
        nil_ = new Node();
        nil_->color = BLACK;
        nil_->left = nil_->right = nil_->parent = nil_;
        root_ = nil_;
    }
    ~RBTree() {
        destroy(root_);
        delete nil_;
    }

    void insert(int key) {
        Node* z = new Node();
        z->key = key;
        z->color = RED;
        z->left = z->right = z->parent = nil_;

        Node* y = nil_;
        Node* x = root_;
        while (x != nil_) {
            y = x;
            if (z->key < x->key) x = x->left;
            else x = x->right;
        }
        z->parent = y;
        if (y == nil_) root_ = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;

        insertFixup(z);
    }

    void print() {
        printRec(root_, 0);
        std::cout << "\n";
    }

private:
    enum Color { RED, BLACK };
    struct Node {
        int key;
        Color color;
        Node* left;
        Node* right;
        Node* parent;
    };

    Node* root_;
    Node* nil_;

    void destroy(Node* x) {
        if (x == nil_) return;
        destroy(x->left);
        destroy(x->right);
        delete x;
    }

    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil_) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil_) root_ = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != nil_) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nil_) root_ = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    void insertFixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        leftRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rightRotate(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root_->color = BLACK;
    }

    void printRec(Node* x, int d) {
        if (x == nil_) return;
        printRec(x->right, d + 1);
        std::cout << std::setw(d * 6) << "" << x->key
                  << (x->color == RED ? "(R)" : "(B)") << "\n";
        printRec(x->left, d + 1);
    }
};

int main() {
    Stack<int> st;
    st.push(1);
    st.push(2);
    st.pop();

    Queue<int> q;
    q.enqueue(10);
    q.enqueue(20);
    q.dequeue();

    RBTree t;
    int a[] = {42, 38, 31, 12, 9, 8};
    for (int x : a) {
        t.insert(x);
        t.print();
    }
    return 0;
}
