#include "PatientBST.h"
#include <iostream>
using namespace std;

// Function that insert single node in BST
// Average: O(log n)
// Worst: O(n)
TreeNode *insert(TreeNode *root, const Patient &p) {
  // Base Case :
  if (root == nullptr) {
    return new TreeNode(p.id, p);
  }
  // Don't insert those node(blocked node) which has the same id as insert
  // before
  if (p.id == root->patientId) {
    return root;
  }
  // if patient id is lesser than root  node value then insert(put/push/add)
  // it to the left subtree of the root node so that it fullfills the BST
  // requirements
  if (p.id < root->patientId) {
    root->left = insert(root->left, p);
  }
  // if patient id is greater than root node value then insert(put/push/add)
  // it to the right subtree of the root node so that it fullfills the BST
  // requirements
  else {
    root->right = insert(root->right, p);
  }
  return root; // return root node simply from the current recursive level
}

// Function that find IS=>left most node in right subtree
TreeNode *getInorderSuccessor(TreeNode *root) {
  while (root != nullptr && root->left != nullptr) {
    root = root->left;
  }
  return root;
}

// Function that delete the node from the BST
// TC:O(logn)
TreeNode *remove(TreeNode *root, int id) {
  // Base Case :
  if (root == nullptr) {
    return nullptr;
  }
  // firsly try  to search(find) that particular id node in BST for
  // delete(pop/remove/eliminate) that specific id node
  // if id value is lesser than root node value ,try to search(find) it to  the
  // left subtree of the root node
  if (id < root->patientId) {
    root->left = remove(root->left, id);
  } else if (id > root->patientId) { // if key value is greater than root node
                                     // value
                                     // ,try to search(find) it to  the right
                                     // subtree of the root node
    root->right = remove(root->right, id);
  } else { // that particular(specific) deleted node has been found(searched)
    // Case I : When the deleted node has either no children node or only has
    // one child node either in Left subtree(side) or in right subtree(side)
    if (root->left == nullptr) {
      TreeNode *temp = root->right;
      delete root;
      return temp;
    } else if (root->right == nullptr) {
      TreeNode *temp = root->left;
      delete root;
      return temp;
    } else { // that specific id node has two child nodes
      // firstly find the Inorder Successor which is the left most  node in
      // the right subtree
      TreeNode *IS = getInorderSuccessor(root->right);
      root->patientId = IS->patientId; // overwrite the old root node value
      root->patientData = IS->patientData;
      root->right = remove(root->right,
                           IS->patientId); // delete the IS of that root
                                           // node to prevent the duplicacy
    }
  }
  return root; // return the root simply from here
}

// TC:O(logn),SC:O(h)
TreeNode *searchByID(TreeNode *root, int id) {
  // Base Case : if the root is null or the root's data matches the id, return
  // the root
  if (!root || root->patientId == id)
    return root;
  // If the id is less than the root's data, search in the left subtree
  if (id < root->patientId)
    return searchByID(root->left, id);
  return searchByID(root->right, id); // else try to search in the right BST
}

// Search by Name (full traversal required)
// TC:O(n) , SC:O(n)
bool searchByName(TreeNode *root, string &name) {
  // Base Case :
  if (!root) {
    return false;
  }

  if (root->patientData.name == name) {
    cout << myName << "  found in record with ID:  " << root->patientData.id
         << endl;
    return true;
  }
  return searchByName(root->left, name) || searchByName(root->right, name);
}
