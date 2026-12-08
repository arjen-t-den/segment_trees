#ifndef NODE_H
#define NODE_H

#include <vector>

class Node {
    private:
        int max;
        int min;
        std::vector<int> contains;
        Node* left;
        Node* right;

    public:
        Node(int min, int max);

        void add_segment(std::vector<int> segment, int segment_ID);
        std::vector<int> query(int query_point);

        void set_min(int new_min) { min = new_min; }
        void set_max(int new_max) { max = new_max; }
        void set_left(Node* new_left) { left = new_left; }
        void set_right(Node* new_right) { right = new_right; }
        
        int get_min() { return min; }
        int get_max() { return max; }
        Node* get_left() { return left; }
        Node*  get_right() { return right; }
};

#endif
