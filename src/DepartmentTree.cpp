// DepartmentTree.cpp
// Purpose: Implementation of the department general tree.
// Author:  Anish Sandaka

#include "DepartmentTree.h"
#include "StringUtils.h"

#include <iostream>
#include <queue>

// Empty tree.
DepartmentTree::DepartmentTree() : root(nullptr), nodeCount(0) {}

// Releases all nodes (postorder delete).
DepartmentTree::~DepartmentTree() {
    destroy(root);
}

// Deletes children first, then the node itself.
void DepartmentTree::destroy(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }
    for (std::size_t i = 0; i < node->children.size(); ++i) {
        destroy(node->children[i]);
    }
    delete node;
}

// Reads departments.txt (DepartmentName|ParentName).
LoadStats DepartmentTree::loadFromFile(const std::string& path, const std::string& fileName) {
    LoadStats stats;
    std::ifstream input;
    if (!FileLoader::openFile(input, path, fileName)) {
        return stats;
    }
    std::vector<std::string> fields;
    int lineNumber = 0;
    while (FileLoader::readRecord(input, lineNumber, fields)) {
        std::string reason = FileLoader::checkFields(fields, 2);
        if (reason.empty()) {
            reason = addDepartmentRecord(fields[0], fields[1]);
        }
        FileLoader::countRecord(stats, fileName, lineNumber, reason);
    }
    return stats;
}

// Applies the root rules, then adds the department under its parent.
// Returns "" if accepted, otherwise the reason it was rejected.
std::string DepartmentTree::addDepartmentRecord(const std::string& name,
                                                const std::string& parentName) {
    bool parentIsNone = StringUtils::equalsIgnoreCase(parentName, "NONE");

    if (root == nullptr) {
        if (!parentIsNone) {
            return "unknown parent '" + parentName +
                   "' (the first department must be the root with parent NONE)";
        }
        return addRoot(name);
    }
    if (parentIsNone) {
        return "department '" + name + "' has parent NONE but a root ('" +
               root->name + "') already exists";
    }
    return addChild(name, parentName);
}

// Creates the root if the tree is empty.
std::string DepartmentTree::addRoot(const std::string& name) {
    std::string trimmed = StringUtils::trim(name);
    if (trimmed.empty()) {
        return "department name cannot be blank";
    }
    if (root != nullptr) {
        return "a root department already exists";
    }
    root = new DepartmentNode(trimmed, nullptr);
    nodeCount = 1;
    return "";
}

// Adds a child to the end of the parent's child list.
std::string DepartmentTree::addChild(const std::string& name, const std::string& parentName) {
    std::string trimmed = StringUtils::trim(name);
    std::string trimmedParent = StringUtils::trim(parentName);
    if (trimmed.empty()) {
        return "department name cannot be blank";
    }
    DepartmentNode* parent = find(trimmedParent);
    if (parent == nullptr) {
        return "unknown parent department '" + trimmedParent + "'";
    }
    DepartmentNode* existing = find(trimmed);
    if (existing != nullptr) {
        return "duplicate department '" + trimmed + "' (already exists as '" +
               existing->name + "')";
    }
    parent->children.push_back(new DepartmentNode(trimmed, parent));
    ++nodeCount;
    return "";
}

// Searches the whole tree in preorder.
DepartmentNode* DepartmentTree::find(const std::string& name) const {
    return findHelper(root, StringUtils::trim(name));
}

// Recursive preorder search.
DepartmentNode* DepartmentTree::findHelper(DepartmentNode* node, const std::string& name) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (StringUtils::equalsIgnoreCase(node->name, name)) {
        return node;
    }
    for (std::size_t i = 0; i < node->children.size(); ++i) {
        DepartmentNode* result = findHelper(node->children[i], name);
        if (result != nullptr) {
            return result;
        }
    }
    return nullptr;
}

// Counts parent links up to the root.
int DepartmentTree::depthOf(const DepartmentNode* node) const {
    int depth = 0;
    while (node != nullptr && node->parent != nullptr) {
        node = node->parent;
        ++depth;
    }
    return depth;
}

// True if the tree has no root.
bool DepartmentTree::isEmpty() const {
    return root == nullptr;
}

// Number of departments.
int DepartmentTree::size() const {
    return nodeCount;
}

// Prints the details of one department or a not-found message.
void DepartmentTree::displaySearch(const std::string& name) const {
    if (isEmpty()) {
        std::cout << "No departments are loaded." << std::endl;
        return;
    }
    const DepartmentNode* node = find(name);
    if (node == nullptr) {
        std::cout << "Department '" << StringUtils::trim(name) << "' was not found." << std::endl;
        return;
    }
    std::cout << "Name: " << node->name << std::endl;
    std::cout << "Parent: " << (node->parent == nullptr ? "None" : node->parent->name) << std::endl;
    std::cout << "Direct children: " << node->children.size() << std::endl;
    std::cout << "Depth: " << depthOf(node) << std::endl;
}

// Preorder with four spaces of indentation per depth level.
void DepartmentTree::displayHierarchy() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded; the department tree is empty." << std::endl;
        return;
    }
    std::vector<const DepartmentNode*> nodes = preorder();
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        std::cout << std::string(4 * depthOf(nodes[i]), ' ') << nodes[i]->name << std::endl;
    }
}

// Preorder sequence, one department per line, no indentation.
void DepartmentTree::displayPreorder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded; the department tree is empty." << std::endl;
        return;
    }
    std::vector<const DepartmentNode*> nodes = preorder();
    std::cout << "Preorder traversal:" << std::endl;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        std::cout << nodes[i]->name << std::endl;
    }
}

// Collects nodes: visit node, then each child subtree in insertion order.
std::vector<const DepartmentNode*> DepartmentTree::preorder() const {
    std::vector<const DepartmentNode*> out;
    preorderHelper(root, out);
    return out;
}

// Recursive preorder step.
void DepartmentTree::preorderHelper(const DepartmentNode* node,
                                    std::vector<const DepartmentNode*>& out) const {
    if (node == nullptr) {
        return;
    }
    out.push_back(node);
    for (std::size_t i = 0; i < node->children.size(); ++i) {
        preorderHelper(node->children[i], out);
    }
}

// Postorder sequence, one department per line, no indentation.
void DepartmentTree::displayPostorder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded; the department tree is empty." << std::endl;
        return;
    }
    std::vector<const DepartmentNode*> nodes = postorder();
    std::cout << "Postorder traversal:" << std::endl;
    for (int i = 0; i < (int)nodes.size(); i++) {
        std::cout << nodes[i]->name << std::endl;
    }
}

// Level-order sequence, one department per line, no indentation.
void DepartmentTree::displayLevelOrder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded; the department tree is empty." << std::endl;
        return;
    }
    std::vector<const DepartmentNode*> nodes = levelOrder();
    std::cout << "Level-order traversal:" << std::endl;
    for (int i = 0; i < (int)nodes.size(); i++) {
        std::cout << nodes[i]->name << std::endl;
    }
}

// Prints the statistics; height is N/A for an empty tree.
void DepartmentTree::displayStatistics() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded." << std::endl;
        std::cout << "Total departments: 0" << std::endl;
        std::cout << "Leaf departments: 0" << std::endl;
        std::cout << "Tree height: N/A" << std::endl;
        std::cout << "Maximum direct children: 0" << std::endl;
        return;
    }
    std::cout << "Total departments: " << size() << std::endl;
    std::cout << "Leaf departments: " << countLeaves() << std::endl;
    std::cout << "Tree height: " << height() << std::endl;
    std::cout << "Maximum direct children: " << maxChildren() << std::endl;
}

// Collects nodes: each child subtree in insertion order, then the node.
std::vector<const DepartmentNode*> DepartmentTree::postorder() const {
    std::vector<const DepartmentNode*> out;
    postorderHelper(root, out);
    return out;
}

// Recursive postorder step.
void DepartmentTree::postorderHelper(const DepartmentNode* node,
                                     std::vector<const DepartmentNode*>& out) const {
    if (node == nullptr) {
        return;
    }
    for (int i = 0; i < (int)node->children.size(); i++) {
        postorderHelper(node->children[i], out);
    }
    out.push_back(node);
}

// Breadth-first: take a node from the queue, record it, then add its
// children to the back of the queue in insertion order.
std::vector<const DepartmentNode*> DepartmentTree::levelOrder() const {
    std::vector<const DepartmentNode*> out;
    if (root == nullptr) {
        return out;
    }
    std::queue<const DepartmentNode*> pending;
    pending.push(root);
    while (!pending.empty()) {
        const DepartmentNode* current = pending.front();
        pending.pop();
        out.push_back(current);
        for (int i = 0; i < (int)current->children.size(); i++) {
            pending.push(current->children[i]);
        }
    }
    return out;
}

// A leaf has no children (a root-only tree has one leaf).
int DepartmentTree::countLeaves() const {
    std::vector<const DepartmentNode*> nodes = preorder();
    int leaves = 0;
    for (int i = 0; i < (int)nodes.size(); i++) {
        if (nodes[i]->children.empty()) {
            leaves++;
        }
    }
    return leaves;
}

// Height = maximum depth (root-only tree has height 0).
int DepartmentTree::height() const {
    return heightHelper(root);
}

// Height of a subtree: -1 for no node, otherwise 1 + tallest child.
int DepartmentTree::heightHelper(const DepartmentNode* node) const {
    if (node == nullptr) {
        return -1;
    }
    int tallest = -1;
    for (int i = 0; i < (int)node->children.size(); i++) {
        int childHeight = heightHelper(node->children[i]);
        if (childHeight > tallest) {
            tallest = childHeight;
        }
    }
    return tallest + 1;
}

// Largest number of direct children of any department.
int DepartmentTree::maxChildren() const {
    std::vector<const DepartmentNode*> nodes = preorder();
    int most = 0;
    for (int i = 0; i < (int)nodes.size(); i++) {
        if ((int)nodes[i]->children.size() > most) {
            most = (int)nodes[i]->children.size();
        }
    }
    return most;
}
