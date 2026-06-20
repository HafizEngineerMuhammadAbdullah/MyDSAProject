// BST is: index for fast lookup

#ifndef PATIENTBST_H
#define PATIENTBST_H
#include "Patient.h"
#include <string>
// Forward declaration (if Patient is in another file)
// create a structure called TreeNode for Binary Tree
// ================= Tree Node =================
struct TreeNode {

  //(key,value) => (Patient Id,Patient Data)
  int patientId;       // key
  Patient patientData; // value
  TreeNode *left;
  TreeNode *right;

  // create a constructor for TreeNode structure
  TreeNode(int id, Patient patientData)
      : patientId(id), patientData(patientData), left(nullptr),
        right(nullptr) {}
};

// ================= BST Functions =================
// Returns the root of the tree after insertion
TreeNode *insert(TreeNode *root,const Patient &p);

// Returns a pointer to the Node (so you can check if it exists/is nullME
TreeNode *searchByID(TreeNode *root, int id);

// Since you're searching by name in an ID-sorted tree, you'll need a traversal
bool searchByName(TreeNode *root, string &name);

// Returns the root after reorganizing for deletion
TreeNode *remove(TreeNode *root, int id);

//Returns the Inorder Successor for Deleted Node
TreeNode* getInorderSuccessor(TreeNode* root);

#endif // PATIENTBST_H
