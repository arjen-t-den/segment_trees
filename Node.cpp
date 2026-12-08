#include "Node.h"

#include <vector>

using namespace std;

Node::Node(int minimum, int maximum) {
    min = minimum;
    max = maximum;
    left = NULL;
    right = NULL;
    contains = {};
}

void Node::add_segment(vector<int> segment, int segment_ID) {
    if ((left == NULL) && (right == NULL)) { //if leaf, add segment and exit
        contains.push_back(segment_ID);
        return;
    }
    if ((min >= segment[0]) && (max <= segment[1])) {
        contains.push_back(segment_ID);
    } else {
        if (left->get_max() >= segment[0]) {
            left->add_segment(segment, segment_ID);
        }
        if (right->get_min() <= segment[1]) {
            right->add_segment(segment, segment_ID);
        }
    }
}

vector<int> Node::query(int query_point) {
    vector<int> reported_intervals = contains;
    vector<int> subtree_intervals;
    if ((left != NULL) && (right != NULL)) { //if not a leaf, continue down the tree
        if ((left->get_max() >= query_point) && (left->get_min() <= query_point)) { //if left contains the point, go down that way
            subtree_intervals = left->query(query_point); //recurse down the tree and return the segments it contains
            reported_intervals.insert(reported_intervals.end(), subtree_intervals.begin(), subtree_intervals.end());
        }
        if ((right->get_max() >= query_point) && (right->get_min() <= query_point)) { //if right contains the point, go down that way
            subtree_intervals = right->query(query_point); //recurse down the tree and return the segments it contains
            reported_intervals.insert(reported_intervals.end(), subtree_intervals.begin(), subtree_intervals.end());
        }
    }

    return reported_intervals; //return intervals
}
