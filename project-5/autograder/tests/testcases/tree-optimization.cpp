#include <vector>
#include <cmath>

struct TreeNode {
    int id;
    double delay;
    TreeNode* left_child;
    TreeNode* right_child;
};

double tree_optimization(int n, TreeNode* root, std::vector<double>& node_upgrade, unsigned int upgrade_budget);

namespace {

// each entry is {delay, left child id, right child id}; -1 means no child; node 0 is the root
struct NodeSpec {
    double delay;
    int left;
    int right;
};

std::vector<TreeNode> build_tree(const std::vector<NodeSpec>& specs) {
    std::vector<TreeNode> nodes(specs.size());
    for(int i = 0; i < (int)specs.size(); ++i) {
        nodes[i] = { i, specs[i].delay, nullptr, nullptr };
    }
    for(int i = 0; i < (int)specs.size(); ++i) {
        if(specs[i].left != -1) nodes[i].left_child = &nodes[specs[i].left];
        if(specs[i].right != -1) nodes[i].right_child = &nodes[specs[i].right];
    }
    return nodes;
}

bool check(const std::vector<NodeSpec>& specs, std::vector<double> node_upgrade, unsigned int upgrade_budget, double sol) {
    std::vector<TreeNode> nodes = build_tree(specs);
    double ans = tree_optimization((int)nodes.size(), &nodes[0], node_upgrade, upgrade_budget);
    return std::fabs(ans - sol) < 1e-9;
}

} // namespace


int main() {

    std::vector<NodeSpec> single = { {5,-1,-1} };
    std::vector<NodeSpec> three = { {3,1,2}, {4,-1,-1}, {6,-1,-1} };
    std::vector<NodeSpec> line = { {10,1,-1}, {10,2,-1}, {10,-1,-1} };
    std::vector<NodeSpec> lopsided = { {2,1,2}, {5,3,4}, {7,-1,-1}, {4,-1,-1}, {6,-1,-1} };
    std::vector<NodeSpec> decimals = { {1.5,1,2}, {2.5,3,-1}, {4.0,-1,4}, {3.0,-1,-1}, {2.0,-1,-1} };
    std::vector<NodeSpec> full = { {4,1,2}, {8,3,4}, {8,5,6}, {3,-1,-1}, {3,-1,-1}, {3,-1,-1}, {3,-1,-1} };
    std::vector<NodeSpec> trap = { {1,1,2}, {10,-1,-1}, {100,-1,-1} };
    std::vector<NodeSpec> big = { {3,1,2}, {6,3,4}, {2,5,6}, {9,7,-1}, {4,-1,8}, {12,-1,-1}, {5,-1,-1}, {2,-1,-1}, {7,-1,-1} };

    double total_score = 17.0;
    double score = 0.0;

    if(check(single, {1}, 1, 1)) ++score;
    if(check(three, {1,2,1}, 1, 7)) ++score;
    if(check(three, {1,2,1}, 2, 5)) ++score;
    if(check(three, {1,2,1}, 3, 3)) ++score;
    if(check(line, {9,1,5}, 1, 21)) ++score;
    if(check(line, {9,1,5}, 2, 16)) ++score;
    if(check(lopsided, {1,1,6,1,2}, 1, 9)) ++score;
    if(check(lopsided, {1,1,6,1,2}, 2, 8)) ++score;
    if(check(lopsided, {1,1,6,1,2}, 3, 8)) ++score;
    if(check(decimals, {0.5,0.5,1.0,1.0,0.5}, 2, 5.0)) ++score;
    if(check(full, {1,2,2,1,1,1,1}, 2, 9)) ++score;
    if(check(full, {1,2,2,1,1,1,1}, 7, 4)) ++score;
    if(check(trap, {0,1,99}, 1, 100)) ++score;
    if(check(big, {1,1,1.5,2,0.5,6,1,1,3}, 1, 17)) ++score;
    if(check(big, {1,1,1.5,2,0.5,6,1,1,3}, 2, 15)) ++score;
    if(check(big, {1,1,1.5,2,0.5,6,1,1,3}, 3, 13)) ++score;
    if(check(big, {1,1,1.5,2,0.5,6,1,1,3}, 5, 9)) ++score;

    RESULT(100*(score / total_score));

    return 0;
}
