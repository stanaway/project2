
#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>
#include <iostream>

using namespace std;

struct DepartmentNode
{
    string name;
    DepartmentNode* parent;
    vector<DepartmentNode*> children;

    DepartmentNode(const string& departmentName)
    {
        name = departmentName;
        parent = nullptr;
    }
};

class DepartmentTree
{
private:
    DepartmentNode* root;

    string trim(const string& str) const;
    string normalizeName(const string& name) const;

    DepartmentNode* findNode(const string& departmentName) const;
    DepartmentNode* findNodeRecursive(
        DepartmentNode* current,
        const string& departmentName) const;

    void displayHierarchyRecursive(
        DepartmentNode* current,
        int depth,
        ostream& output) const;

    void preorderRecursive(
        DepartmentNode* current,
        ostream& output,
        bool& first) const;

    // Postorder traversal helper
    void postorderRecursive(
        DepartmentNode* current,
        ostream& output,
        bool& first) const;

    // Department counting helpers
    int countDepartments(DepartmentNode* current) const;
    int countLeaves(DepartmentNode* current) const;
    int getHeight(DepartmentNode* current) const;

    int getDepth(DepartmentNode* node) const;

    void deleteTree(DepartmentNode* node);

public:
    DepartmentTree();
    ~DepartmentTree();

    DepartmentTree(const DepartmentTree&) = delete;
    DepartmentTree& operator=(const DepartmentTree&) = delete;

    void loadFromFile(
        const string& fileName,
        const string& displayFileName = "departments.txt");

    bool addDepartment(
        const string& departmentName,
        const string& parentName,
        string& errorMessage);

    bool searchDepartment(
        const string& departmentName,
        ostream& output = cout) const;

    void displayHierarchy(ostream& output = cout) const;
    void displayPreorder(ostream& output = cout) const;

    // Additional traversal functions
    void displayPostorder(ostream& output = cout) const;
    void displayLevelOrder(ostream& output = cout) const;

    // Department statistics
    void displayStatistics(ostream& output = cout) const;

    bool isEmpty() const;
};

#endif
