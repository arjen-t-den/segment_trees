#include <climits>
#include <iostream>
#include <tuple>
#include <vector>

#include "Node.h"

using namespace std;

//inefficient, replace later
void bubble_sort(vector<int>& v) {
    int n = v.size();

    //outer loop that corresponds to the number of elements to be sorted
    for (int i = 0; i < n - 1; i++) {

        //last i elements are already in the right location
        for (int j = 0; j < n - i - 1; j++) {
          
          	//comparing adjacent elements
            if (v[j] > v[j + 1])
              
              	//swapping if in the wrong order
                swap(v[j], v[j + 1]);
        }
    }
}

//inefficient, replace later
//not currently used
void bubble_sort_intervals_by_end(vector<tuple<int, int>>& v) {
    int n = v.size();

    // Outer loop that corresponds to the number of
    // elements to be sorted
    for (int i = 0; i < n - 1; i++) {

        // Last i elements are already
        // in place
        for (int j = 0; j < n - i - 1; j++) {
          
          	// Comparing adjacent elements
            if (get<1>(v[j]) > get<1>(v[j + 1]))
              
              	// Swapping if in the wrong order
                swap(v[j], v[j + 1]);
        }
    }
}


//splits the given intervals into the elementary intervals
vector<tuple<int, int>> get_elementary_intervals(vector<tuple<int, int>>& intervals) {

    vector<int> partition_points;
    
    //-infinity and infinity will always be bounds, here represented as INT_MIN and INT_MAX
    partition_points.push_back(INT_MIN);
    for (int i=0;i<intervals.size();i++) { //finds points where intervals begin and ends
        partition_points.push_back(get<0>(intervals[i]));
        partition_points.push_back(get<1>(intervals[i]));
    }
    partition_points.push_back(INT_MAX);

    bubble_sort(partition_points); //sorts the partition points into order

    int partition_num = partition_points.size();
    for (int i=0;i<partition_num;i++) { //prints for testing purposes
        cout << partition_points[i] << ", ";
    }
    
    cout << "\r\n";

    vector<tuple<int, int>> elementary_intervals;
    for (int i=0;i<partition_num;i++) { //make elementary intervals out of partition points
        elementary_intervals.push_back(make_tuple(partition_points[i], partition_points[i]));
    }

    return elementary_intervals;
}

//builds a binary tree from the bottom up, currently broken
Node* build_tree(vector<tuple<int, int>> elementary_intervals) {
    vector<Node*> Nodes;
    for (int i=0;i<elementary_intervals.size();i++) { // creates bottom row of tree
        Node* new_Node = new Node(get<0>(elementary_intervals[i]), get<1>(elementary_intervals[i]));
        Nodes.push_back(new_Node);
    }

    vector<Node*> prev_row = Nodes;
    vector<Node*> new_row;
    while(prev_row.size() > 1) { //iterates over the highest level of the tree, making a new level until there's 1 root node
        for (int i=0;i<prev_row.size();i=i+2) {
            new_row.push_back(new Node(prev_row[i]->get_left()->get_min(), prev_row[i]->get_right()->get_max()));
            int row_size = new_row.size();

            new_row[row_size-1]->set_left(prev_row[i]); //sets a pointer in the parent node to the left node
            new_row[row_size-1]->set_right(prev_row[i+1]); //sets a pointer in the parent node to the right node
            
            if ((prev_row.size() - i) == 3) {
                new_row.push_back(prev_row[i+1]);
            }
            prev_row = new_row;

            cout << "current layer: " << i << "\r\n";
            for (int j=0;j<prev_row.size();j++) {
                cout << "    min: " << prev_row[j]->get_min() << "max : " << prev_row[j]->get_max() << "\r\n";
            }
            new_row.clear();
        }
    }

    return prev_row[0];
}

int main() {
    vector<tuple<int, int>> intervals;
    intervals.push_back(make_tuple(5,10)); //will make it read from a file later
    intervals.push_back(make_tuple(2,17));
    intervals.push_back(make_tuple(34,56));
    intervals.push_back(make_tuple(13,17));
    intervals.push_back(make_tuple(16,28));
    intervals.push_back(make_tuple(23,44));
    intervals.push_back(make_tuple(43,53));

    vector<tuple<int, int>> elementary_intervals = get_elementary_intervals(intervals);
   
    Node* tree = build_tree(elementary_intervals);
    cout << "min: " << tree->get_min() << "max: " << tree->get_max();
    for (int i=0;i<elementary_intervals.size()-1;i++) {
        cout << "<" << get<0>(elementary_intervals[i]) << ", " << get<1>(elementary_intervals[i+1]) << ">\r\n";
    }
}
