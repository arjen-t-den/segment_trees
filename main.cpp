#include <climits>
#include <iostream>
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
/*void bubble_sort_intervals_by_end(vector<tuple<int, int>>& v) {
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
}*/


//splits the given intervals into the elementary intervals
vector<vector<int>> get_elementary_intervals(vector<vector<int>>& intervals) {
    
    vector<int> partition_points;

    //-infinity and infinity will always be bounds, here represented as INT_MIN and INT_MAX
    partition_points.push_back(INT_MIN);
    for (int i=0;i<intervals.size();i++) {
        partition_points.push_back(intervals[i][0]);
        partition_points.push_back(intervals[i][1]);
    }
    partition_points.push_back(INT_MAX);

    bubble_sort(partition_points); //sorts the partition points into order

    vector<vector<int>> elementary_intervals;
    for (int i=0;i<partition_points.size()-1;i++) { //makes elementary intervals out of partition points
        elementary_intervals.push_back({partition_points[i], partition_points[i+1]});
    }

    return elementary_intervals;
}

//builds a binary tree from the bottom up
Node* build_tree(vector<vector<int>> elementary_intervals) {
    vector<Node*> Nodes;
    Node* new_Node;
    for (int i=0;i<elementary_intervals.size();i++) { //creates bottom row of tree
        new_Node = new Node(elementary_intervals[i][0], elementary_intervals[i][1]);
        Nodes.push_back(new_Node);
    }


    vector<Node*> prev_row = Nodes;
    vector<Node*> new_row;
    
    int row_count = 0;
    while (prev_row.size() > 1) { //interates over the highest level of the tree, making a new layer until there's 1 root node
        for (int i=0;i<(prev_row.size());i=i+2) {
            if ((prev_row.size() - i) == 1) {
                new_row.push_back(prev_row[i]);
                continue;
            }

            new_Node = new Node(prev_row[i]->get_min(), prev_row[i+1]->get_max());
            new_row.push_back(new_Node);
            int row_size = new_row.size();

            new_row[row_size-1]->set_left(prev_row[i]); //sets a pointer in the parent node to the left node
            new_row[row_size-1]->set_right(prev_row[i+1]); //sets a pointer in the parent node to the right node

        }
        cout << "row " << row_count << " complete\r\n";
        row_count++;

        prev_row = new_row;
        new_row.clear();
    }

    return prev_row[0];
}

int main() {
    
    vector<vector<int>> intervals;
    intervals.push_back({5, 10, 0}); //startpoint, endpoint, segmentID
    intervals.push_back({2, 17, 1}); //will change it to read from a file later
    intervals.push_back({34, 56, 2});
    intervals.push_back({13, 17, 3});
    intervals.push_back({16, 28, 4});
    intervals.push_back({23, 44, 5});
    intervals.push_back({43, 53, 6});

    vector<vector<int>> elementary_intervals = get_elementary_intervals(intervals);

    for (int i=0;i<elementary_intervals.size();i++) {
        cout << "{ " << elementary_intervals[i][0] << ", " << elementary_intervals[i][1] << " }\r\n";
    }

    Node* tree = build_tree(elementary_intervals);
    
    for (int i=0;i<intervals.size();i++) {
        tree->add_segment(intervals[i], intervals[i][2]);
    }


    return 0;
}
