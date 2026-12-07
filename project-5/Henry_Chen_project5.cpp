#include <vector>
#include <string>
#include <queue>


// be sure to change FIRSTNAME and LASTNAME with your own first and last name
#include "Henry_Chen_project5.h"

using namespace std;


/****************
 * INSTRUCTIONS *
 ****************
 *
 * - Replace all instances of "Firstname_Lastname" with your firstname and
 *   your last name. This include the .h and .cpp files, along with the
 *   header guards at the top of the .h file.
 *
 * - Implement solutions to the problems described below.
 *   You must follow the specifications as written below.
 *
 * - Certain function signatures may not be modified (as it will affect auto
 *   grading). These functions will be specified.
 *
 * - You are allowed to add helper functions. Be sure to add the appropriate
 *   function prototypes in "Firstname_Lastname_project5.h."
 *
 * - If you are working in a group, please modify the comments directly below.
 *   
 * - IMPORTANT: If you are working in a group, every member is expected to submit their
 *   source code individually.
 *
 */


/*** GROUP PROJECT ***/
// Please list ALL of your other group members as comments below.
//   Member 1
//   Member 2



/* Problem 1: Light Post Problem (Trees + Dynamic Programming)
 *
 * 25 points
 *
 * This problem is an extension of the Binary Tree Cameras problem from LeetCode 
 * we did in class (https://leetcode.com/problems/binary-tree-cameras/description/).
 *
 * Problem: You are given an "unrooted" tree (i.e., an undirected graph with no 
 * cycles and exactly n-1 edges for n nodes). Any node could be picked arbitrarily
 * as the root. Moreover, this is a general tree in that a node can have any
 * number of children.
 *
 * You need to select a subset of nodes to place light towers to illuminate all
 * nodes. When a light tower is placed on a node, it illuminates:
 *  - The node the light tower is placed on; and
 *  - All neighbors of that node (i.e., all children and its parent).
 * Additionally, each node has a cost associated with placing a light tower on it.
 *
 * Your objective is to illuminate all nodes in the graph such that the cost
 * of the placed light towers is minimized. 
 *
 * The output of your solution will be a pair<int, vector<int>>. The first
 * element of the pair is the cost of the 
 *
 * Assumptions
 *  - The given graph has nodes uniquely labeled from 0 to n-1.
 *  - The function has 3 input parameters:
 *      - int n: number of Nodes in the graph.
 *      - vector<Edge>& edges: list of edges in the graph.
 *      - vector<int>& costs: vector of costs such that node i has cost 
 *        costs[i].
 *  - The function outputs a pair of type <int, vector<int>> with the
 *    following properties:
 *      - pair.first is an integer representing the minimum computed cost
 *      - pair.second is a vector of integers representing the ids of each
 *        node which has a light post placed on it (in other words, this
 *        is your subset of nodes you have chosen to minimize the costs).
 *  - edges will be a valid tree (though it will not have a root).
 *
 * Additional Information
 *  - There is a "Node" struct defined in the header file which you may use
 *    in your implementation if you think it will be helfpul.
 *  - Think about if it matters which node you choose as the root
 *
 * Grading
 *  - Your algorithm must run in poolynoimial time in the size of the input.
 * 
 * Examples
 *  - (n=1, edges = {}, costs = {5}) -> { 5, {0}}
 *  - (n=2, edges = { (0,1) }, costs = {1,2}) -> { 1, {0}}
 *  - (n=3, edges = { (0,1), (0,2) }, costs = {50, 2, 3}) -> {5, {1,2}}
 */

// Do not modify this function signature
pair<int, vector<int>> light_post_problem(int n, const vector<Edge>& edges, const vector<int>& costs) {
    const int INF = 1000000000;

    // Since tree has no root, edges go both ways
    vector<vector<int>> adj(n, vector<int>{});
    for (const Edge& edge : edges) {
        adj[edge.u].push_back(edge.v);
        adj[edge.v].push_back(edge.u);
    }

    // Bfs from a "node 0" (since theres no root) to get an order and each node's parent
    vector<int> order = {};
    vector<int> parent(n, -1);
    queue<int> to_visit;
    to_visit.push(0);
    while (!to_visit.empty()) {
        int curr = to_visit.front();
        to_visit.pop();
        order.push_back(curr);
        for (int child : adj[curr]) {
            if (child != parent[curr]) {
                parent[child] = curr;
                to_visit.push(child);
            }
        }
    }

    // There are 3 states for each node (have, cover, wait)
    // have[v] means that v has a tower
    // cover[v] means that v has no tower, but a child lights it
    // wait[v] means that v has no tower and its parent must light it
    vector<int> have(n, 0);
    vector<int> cover(n, INF);
    vector<int> wait(n, 0);

    // Reverse BFS order so children finishes before the parents
    for (int i = n - 1; i >= 0; i--) {
        int curr = order[i];
        int sum_have = costs[curr];
        int sum_wait = 0;
        int sum_cover = 0;
        int num_children = 0;
        bool any_have = false;
        int best_diff = INF;

        for (int child : adj[curr]) {
            if (child == parent[curr]) {
                continue;
            }
            num_children++;

            // Grab the cheapest if the tower is here
            sum_have += min(have[child], min(cover[child], wait[child]));

            // If no tower here and parent lights us, so kids must light themselves
            sum_wait += cover[child];

            // If no tower here but a kid lights us, so we use the cheaper of have/cover for each kid
            if (have[child] <= cover[child]) {
                sum_cover += have[child];
                any_have = true;
            }
            else {
                sum_cover += cover[child];
                best_diff = min(best_diff, have[child] - cover[child]);
            }
        }

        have[curr] = sum_have;
        wait[curr] = min(sum_wait, INF);

        // If leaf has no kids, then nothing can light it from "below"
        if (num_children == 0) {
            cover[curr] = INF;
        }
        // If a kid already has a tower, then we are lit up
        else if (any_have) {
            cover[curr] = min(sum_cover, INF);
        }
        // If no kid has a tower, then force the cheapest one to get a tower
        else {
            cover[curr] = min(sum_cover + best_diff, INF);
        }
    }

    // Theres the 3 states, 0 = have, 1 = cover, 2 = wait
    vector<int> state(n, 0);
    vector<int> result = {};

    int total = min(have[0], cover[0]);
    state[0] = (have[0] <= cover[0]) ? 0 : 1;

    // Top down traversal, we decide each child's state, then collect towers
    for (int curr : order) {
        // If tower here, we make each kid pick its cheapest state
        if (state[curr] == 0) {
            result.push_back(curr);

            for (int child : adj[curr]) {
                if (child == parent[curr]) {
                    continue;
                }
                int best = have[child];
                state[child] = 0;
                if (cover[child] < best) {
                    best = cover[child];
                    state[child] = 1;
                }
                if (wait[child] < best) {
                    best = wait[child];
                    state[child] = 2;
                }
            }
        }
        // If a kid has to light us, then we do the same choice as above
        else if (state[curr] == 1) {
            int force_child = -1;
            int best_diff = INF;
            bool any_have = false;

            for (int child : adj[curr]) {
                if (child == parent[curr]) {
                    continue;
                }
                if (have[child] <= cover[child]) {
                    state[child] = 0;
                    any_have = true;
                }
                else {
                    state[child] = 1;
                    if (have[child] - cover[child] < best_diff) {
                        best_diff = have[child] - cover[child];
                        force_child = child;
                    }
                }
            }
            // If nobody has lit us yet, we flip the cheapest kid to have
            if (!any_have) {
                state[force_child] = 0;
            }
        }
        else {
            for (int child : adj[curr]) {
                if (child != parent[curr]) {
                    state[child] = 1;
                }
            }
        }
    }

    return {total, result};
}

/* Problem 2: Smallest Subset Sum (Dynamic Programming)
 * 
 * 25 points
 *
 * In this problem, you will tackle the classic subset sum problem, but with a twist.
 *
 * Subset Sum Overview: First, recall the subset sum problem. 
 *  - Input: A list of n positive integers A = {a_1, ..., a_n} and a target value T.
 *  - Output: true if there exists a set S, which is a subset of {1,...,n} such that
 *      sum(A[i], i in S) = T, false otherwise.
 *    Equivalently written in C++:
 *      int sum = 0;
 *      for(i in S): sum += A[i];
 *      return (sum == T);
 *
 * Basic Dynamic Programming Algorithm; Runtime: O(nT)
 *  - We can solve the above formulation of the subset sum problem using
 *    a table of booleans M of dimensions M [1..n][0..T]. For every i=1 to
 *    n and j=0 to T, set M[i][j] = true if and only if a target sum of
 *    j can be formed from a subset of {a_1, ..., a_i} (and false otherwise).
 *      - Base cases:
 *          - M[i][0] = true for all i=1 to n (empty set has zero sum).
 *          - M[1][a_1] = true (singleton case).
 *          - M[1][j] = false for all j != a_1.
 *      - Induction: for i > 1
 *          M[i][j] = true if 
 *              M[i-1][j] = true || (j >= a_i) && (M[i-1][j-a_i] = true)
 *          (false otherwise)
 *  - Then, M[n][T] is the answer to the problem (i.e., if it is true then
 *    there exists a subset satisfying the subset sum property).
 *
 * Smallest Subset Sum: In this problem, you are tasked with solving the subset
 * sum problem, but with the following twists: 
 *  1. You must return the subset S such that sum(A[i], i in S) = T.
 *  2. S must be the smallest possible subset satisfying 1 above.
 *  3. S must be the lexicographically first subset (as there could be multiple
 *     smallest subsets).
 * Consider the following example to help your understanding:
 *  - Input: A = {1, 1, 2, 3, 1, 4}, T = 5
 *  - There are 8 possible subsets for the target sum:
 *      1. {A[1], A[2], A[3], A[5]} = {1, 1, 2, 1}
 *      2. {A[1], A[2], A[4]} = {1, 1, 3}
 *      3. {A[1], A[4], A[5]} = {1, 3, 1}
 *      4. {A[1], A[6]} = {1, 4}
 *      5. {A[2], A[4], A[5]} = {1, 3, 1}
 *      6. {A[2], A[6]} = {1, 4}
 *      7. {A[3], A[4]} = {2, 3}
 *      8. {A[5], A[6]} = {1, 4}
 *    Subsets 4, 6, 7, 8 are all of size 2, so they are the smallest ones.
 *  - Output: S = {1, 6}
 *      Reason: A[1]+A[6] == 5 
 *              && S.size() == 2 
 *              && {1,6} is lexicographically smaller than {2,6}, {3,4}, and {5,6}
 *              (note this is left-right ordering of the vector).
 *  
 * Assumptions
 *  - The function has 3 input parameters
 *      - unsigned int n: number of elements in the vector 'values'.
 *      - unsigned int t: target sum (assumed >= 1).
 *      - vector<pair<unsigned int, string>>& values: vector of pairs with 
 *        the following properties: for i=0 to n-1, p = values[i]:
 *          - p.first = A[i+1] (the vector of values to be summed to target t).
 *            Always assumed to be >= 1.
 *          - p.second = just some string that is tied to the value A[i+1].
 *  - The function outputs a vector<pair<unsigned int, string>> with the following
 *    properties: let out be this vector
 *      unsigned int sum = 0;
 *      vector<unsigned int> order;
 *      for(i = 0; i < out.size(); ++i) {
 *          unsigned int idx = out[i].first;
 *          sum += values[idx].first;
 *          out[i].second == values[idx].second; // the strings match as well!
 *          order.push_back(idx);
 *      }
 *      sum == t; // should be true!
 *      order is lexicographic minimum subset
 *
 * Other Information
 *  - The strings in pair<unsigned int, string> here are to help distinguish elements of
 *    the set from each other, since integers within the set are not assumed to be unique.
 *    For exmple, if we modify the above example to
 *      values = { {1, "dog"}, {1, "cat"}, {2, "bird"}, {3, "mouse"}, {1, "snake"}, {4, "fish"} }
 *    Then setting t = 5, the returned answer would be
 *      out = { {1, "dog"}, {4, "fish"} }.
 *
 * Grading
 *  - Your solution must be asymptotically equivalent to the basic subset sum problem.
 *    That is, you must run in time O(nT). Note this means that you cannot enumerate
 *    all possible subsets! Doing so will only give you a maximum of 5 points.
 *  - A maximum of 15 points will be given to those who return a minimum sized solution, but
 *    not the lexicographically smallest one.
 */

// Do not modify this function signature
vector<pair<unsigned int,string>> smallest_subset_sum(unsigned int n, unsigned int t, const vector<pair<unsigned int, string>>& values) {
    const int INF = 1000000000;

    // M[i][j] is the fewest items we need to make sum j 
    vector<vector<int>> M(n + 1, vector<int>(t + 1, INF));

    // Base case
    M[n][0] = 0;

    // Fill the table from the last item up to the first
    for (int i = (int)n - 1; i >= 0; i--) {
        for (unsigned int j = 0; j <= t; j++) {
            // Skip item i
            M[i][j] = M[i + 1][j];

            // Take item i only if it fits
            if (j >= values[i].first && M[i + 1][j - values[i].first] != INF) {
                M[i][j] = std::min(M[i][j], M[i + 1][j - values[i].first] + 1);
            }
        }
    }

    vector<pair<unsigned int,string>> result = {};

    // If we don't have a way to make t
    if (M[0][t] == INF) {
        return result;
    }

    // Start from item 0 and rebuild the subset
    unsigned int remaining = t;
    for (unsigned int i = 0; i < n; i++) {
        if (remaining == 0) {
            break;
        }

        // Take item i if it still keeps us at the smallest size
        if (values[i].first <= remaining &&
            M[i + 1][remaining - values[i].first] != INF &&
            M[i + 1][remaining - values[i].first] + 1 == M[i][remaining]) {

            result.push_back(values[i]);
            remaining -= values[i].first;
        }
    }

    return result;
}

/* Tree Optimization (Trees + Dynamic Programming)
 *
 * 25 points
 *
 * In this problem, you are given the root of a binary tree (given in the
 * defined TreeNode struct). Each node in the tree has a unique ID, a delay
 * (given as a double), and a pointer to its left and right child.
 *
 * This binary tree represents a "data processing system" which operates as
 * follows:
 * - data enters the leaves of the tree at time zero
 * - nodes/vertices in the tree perform some abstract processing operations
 *   on their inputs. Internal nodes receive inputs from their children.
 * - Each node v in the tree behaves as follows:
 *   - When *all* of its inputs are available, it begins its processing
 *     operation.
 *   - If v is a leaf node, it begins processing at time zero.
 *   - If v is an internal node, it begins its processing when its children
 *     have completed their processing.
 *   - The "processing time" of v is given as the double delay.
 * - The "latency" of the entire tree is determined by the recursive function
 *   latency defined in the header file, given by the following pseudocode:
 *
 *   float latency(TreeNode* v):
 *      if v is null: return 0.0
 *      otherwise return max(latency(v->left), latency(v->right)) + v->delay;
 *
 *   In other words, an internal node must wait until both of its children
 *   have finished processing their data before performing its processing. The
 *   latency of the entire tree rooted at TreeNode* root is given by
 *   latency(root).
 *
 * In this problem, you are tasked with minimizing the overall latency of the 
 * given tree rooted at TreeNode* root. To do this, you are given two 
 * additional inputs:
 * - vector<double> node_upgrade: a vector of size n, representing the upgraded
 *   delay of a node v. In other words, upgrading a node v is done as:
 *      v->delay = node_upgrade[v->id]
 *   Note: this means that node_upgrade[v->id] < v->delay for every node v.
 * - unsigned int upgrade_budget: the number of node upgrades you can perform.
 *   For example, if upgrade_budget = 5, then you can only upgrade 5 nodes in 
 *   the tree. Note taht upgrade_budget will always be at least 1, and can be
 *   at most n.
 *
 * You are required to output the new optimized latency of the tree after
 * performing upgrade_budget number of upgrades.
 *
 * To get started:
 * - Assume TreeNode* r is the root of the entire tree
 * - For a node v and number of upgrades k, let OPT[v->id, k] be the minimum
 *   achievable latency of the *subtree* rooted at v with at most k nodes in
 *   this subtree being upgrades
 *      - So OPT[r->id, upgrade_budget] is your overall answer
 * 
 * Determine how to compute OPT[v->id, k] and think about how to ensure this
 * is both correct and optimal.
 *
 * Something to think about: imagine you are in charge of the subtree rooted
 *  at some node v and you have a budget of k upgrades. Your task is to, at
 *  a minimum, determine "how to best distribute my budget of k upgrades
 *  between myself and my two substrees".
 *
 */

vector<double> tree_optimization_helper(TreeNode* v, vector<double>& node_upgrade, int budget) {

    // Empty tree 
    if (v == nullptr) {
        return vector<double>{0.0};
    }

    vector<double> left = tree_optimization_helper(v->left_child, node_upgrade, budget);
    vector<double> right = tree_optimization_helper(v->right_child, node_upgrade, budget);

    // We can't use more upgrades than nodes in this subtree
    int left_max = (int)left.size() - 1;
    int right_max = (int)right.size() - 1;
    int m = std::min(budget, left_max + right_max + 1);

    vector<double> result(m + 1, 1e18);


    for (int a = 0; a <= left_max; a++) {
        for (int b = 0; b <= right_max; b++) {
            // We wait on the slower child
            double slowest = std::max(left[a], right[b]);

            // If we don't upgrade v, then use a + b upgrades
            if (a + b <= m) {
                result[a + b] = std::min(result[a + b], slowest + v->delay);
            }

            // If we upgrade v, it costs 1 extra upgrade
            if (a + b + 1 <= m) {
                result[a + b + 1] = std::min(result[a + b + 1], slowest + node_upgrade[v->id]);
            }
        }
    }

    // "At most k" means we can have even more upgrades
    for (int k = 1; k <= m; k++) {
        result[k] = std::min(result[k], result[k - 1]);
    }

    return result;
}

double tree_optimization(int n, TreeNode* root, vector<double>& node_upgrade, unsigned int upgrade_budget) {
    // Your code here!
    vector<double> result = tree_optimization_helper(root, node_upgrade, (int)upgrade_budget);

    // The last spot is the most upgrades we can use, which is the best answer
    return result.back();
}

int main() {
    return 0;
}

