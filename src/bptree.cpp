#include "global.h"
BPlusTreeNode* BPlusTree::findleaf(int key) {
    BPlusTreeNode* curr = root;
    while (!curr->isLeaf) {
        int i = 0;
        while (i < curr->keys.size() && key > curr->keys[i]) i++;
        curr = curr->child[i];
    }
    return curr;
}
BPlusTreeNode* findParent(BPlusTreeNode* current, BPlusTreeNode* child) {
    if (current->isLeaf || current->child.empty()){
        return nullptr;}

    for (BPlusTreeNode* c : current->child) {
        if (c == child) {return current;}
        BPlusTreeNode* res = findParent(c, child);
        if (res != nullptr) {return res;}
    }
    return nullptr;
}

void BPlusTree::insertkey(int key, int value) {
    BPlusTreeNode* leaf = findleaf(key);

    // Insert into the leaf
    auto it = lower_bound(leaf->keys.begin(), leaf->keys.end(), key);
    int idx = it - leaf->keys.begin();
    leaf->keys.insert(it, key);
    leaf->values.insert(leaf->values.begin() + idx, value);
    
    if (leaf->keys.size() > maxkeys) {
        // Split the leaf node
        BPlusTreeNode* newLeaf = new BPlusTreeNode(true);
        int mid = (maxkeys + 1) / 2;

        newLeaf->keys.assign(leaf->keys.begin() + mid, leaf->keys.end());
        newLeaf->values.assign(leaf->values.begin() + mid, leaf->values.end());

        leaf->keys.resize(mid);
        leaf->values.resize(mid);

        newLeaf->next = leaf->next;
        leaf->next = newLeaf;

        // Promote the first key of the new leaf
        if (leaf == root) {
            BPlusTreeNode* newRoot = new BPlusTreeNode(false);
            newRoot->keys.push_back(newLeaf->keys[0]);
            newRoot->child.push_back(leaf);
            newRoot->child.push_back(newLeaf);
            root = newRoot;
        } else {
            
            _insertInternal(newLeaf->keys[0],  findParent(root,leaf), newLeaf);
        }
    }
}

void BPlusTree::_insertInternal(int key, BPlusTreeNode* parent, BPlusTreeNode* child) {
    if (!parent) {
        parent = root;
        if (parent->isLeaf) return;
    }

    int i = 0;
    while (i < parent->keys.size() && key > parent->keys[i]) i++;
    parent->keys.insert(parent->keys.begin() + i, key);
    parent->child.insert(parent->child.begin() + i + 1, child);

    if (parent->keys.size() > maxkeys) {
        int mid = (maxkeys + 1) / 2;
        BPlusTreeNode* newInternal = new BPlusTreeNode(false);

        newInternal->keys.assign(parent->keys.begin() + mid + 1, parent->keys.end());
        newInternal->child.assign(parent->child.begin() + mid + 1, parent->child.end());

        int upKey = parent->keys[mid];

        parent->keys.resize(mid);
        parent->child.resize(mid + 1);

        if (parent == root) {
            BPlusTreeNode* newRoot = new BPlusTreeNode(false);
            newRoot->keys.push_back(upKey);
            newRoot->child.push_back(parent);
            newRoot->child.push_back(newInternal);
            root = newRoot;
        } else {
            _insertInternal(upKey, findParent(root, parent), newInternal); // propagate up
        }
    }
}
vector<int> BPlusTree::searchkey(int key) {
    vector<int> result;
    BPlusTreeNode* leaf = findleaf(key);

    while (leaf != nullptr) {
        for (int i = 0; i < leaf->keys.size(); ++i) {
            if (leaf->keys[i] == key) {
                result.push_back(leaf->values[i]);
            } else if (leaf->keys[i] > key) {
                return result;
            }
        }
        leaf = leaf->next; // Go to the next leaf node
    }

    return result;
}
BPlusTreeNode* BPlusTree::getLeftmostLeaf() {
    BPlusTreeNode* current = root;

    while (!current->isLeaf) {
        current = current->child[0]; // Go to the leftmost child
    }

    return current; // This is the leftmost leaf
}

vector<int> BPlusTree::searchLessThan(int key) {
    vector<int> result;
    BPlusTreeNode* leaf = getLeftmostLeaf();
    while (leaf != nullptr) {
        for (int i = 0; i < leaf->keys.size(); ++i) {
            if (leaf->keys[i] < key)
                result.push_back(leaf->values[i]);
            else
                return result;
        }
        leaf = leaf->next;
    }
    return result;
}

vector<int> BPlusTree::searchGreaterThan(int key) {
    vector<int> result;
    BPlusTreeNode* leaf = findleaf(key);

    while (leaf != nullptr) {
        for (int i = 0; i < leaf->keys.size(); ++i) {
            if (leaf->keys[i] <= key)
                continue;
            result.push_back(leaf->values[i]);
        }
        leaf = leaf->next;
    }
    return result;
}

void BPlusTree::printTree() {
    vector<BPlusTreeNode*> level;
    level.push_back(root);
    int depth = 0;

    while (!level.empty()) {
        vector<BPlusTreeNode*> next_level;
        cout << "Level " << depth << ": ";
        for (auto node : level) {
            cout << "[";
            for (int i = 0; i < node->keys.size(); ++i) {
                cout << node->keys[i];
                if (i != node->keys.size() - 1) cout << ", ";
            }
            cout << "] ";
            if (!node->isLeaf) {
                next_level.insert(next_level.end(), node->child.begin(), node->child.end());
            }
        }
        cout << "\n";
        level = next_level;
        depth++;
    }
}
void BPlusTree::clear() {
    clearRecursive(root);
    root = new BPlusTreeNode(true);  // Reset to an empty leaf node
}

// Helper function to recursively delete nodes
void BPlusTree::clearRecursive(BPlusTreeNode* node) {
    if (!node) return;

    if (!node->isLeaf) {
        for (BPlusTreeNode* child : node->child) {
            clearRecursive(child);
        }
    }

    delete node;
}
// void BPlusTree::deleteKey(int key) {
//     BPlusTreeNode* leaf = findleaf(key);

//     auto it = find(leaf->keys.begin(), leaf->keys.end(), key);
//     if (it == leaf->keys.end()) {
//         cout << "Key " << key << " not found.\n";
//         return;
//     }

//     _deleteFromLeaf(leaf, key);
// }


// void BPlusTree::_deleteFromLeaf(BPlusTreeNode* leaf, int key) {
//     int idx = -1;
//     for (int i = 0; i < leaf->keys.size(); ++i) {
//         if (leaf->keys[i] == key) {
//             idx = i;
//             break;
//         }
//     }

//     if (idx != -1) {
//         leaf->keys.erase(leaf->keys.begin() + idx);
//         leaf->values.erase(leaf->values.begin() + idx);
//     }

//     int minKeys = ceil((maxkeys + 1) / 2.0) - 1;

//     if (leaf == root) {
//         // If root is leaf and becomes empty
//         if (leaf->keys.empty()) {
//             delete root;
//             root = new BPlusTreeNode(true);
//         }
//         return;
//     }

//     if (leaf->keys.size() >= minKeys) return;

//     // Underflow handling
//     BPlusTreeNode* parent = findParent(root, leaf);
//     int idxInParent = -1;
//     for (int i = 0; i < parent->child.size(); ++i) {
//         if (parent->child[i] == leaf) {
//             idxInParent = i;
//             break;
//         }
//     }

//     BPlusTreeNode* leftSibling = (idxInParent > 0) ? parent->child[idxInParent - 1] : nullptr;
//     BPlusTreeNode* rightSibling = (idxInParent < parent->child.size() - 1) ? parent->child[idxInParent + 1] : nullptr;

//     // Try borrowing from left
//     if (leftSibling && leftSibling->keys.size() > minKeys) {
//         leaf->keys.insert(leaf->keys.begin(), leftSibling->keys.back());
//         leaf->values.insert(leaf->values.begin(), leftSibling->values.back());
//         leftSibling->keys.pop_back();
//         leftSibling->values.pop_back();

//         parent->keys[idxInParent - 1] = leaf->keys[0];
//         return;
//     }

//     // Try borrowing from right
//     if (rightSibling && rightSibling->keys.size() > minKeys) {
//         leaf->keys.push_back(rightSibling->keys.front());
//         leaf->values.push_back(rightSibling->values.front());
//         rightSibling->keys.erase(rightSibling->keys.begin());
//         rightSibling->values.erase(rightSibling->values.begin());

//         parent->keys[idxInParent] = rightSibling->keys[0];
//         return;
//     }

//     // Merge with left sibling
//     if (leftSibling) {
//         leftSibling->keys.insert(leftSibling->keys.end(), leaf->keys.begin(), leaf->keys.end());
//         leftSibling->values.insert(leftSibling->values.end(), leaf->values.begin(), leaf->values.end());
//         leftSibling->next = leaf->next;

//         parent->keys.erase(parent->keys.begin() + idxInParent - 1);
//         parent->child.erase(parent->child.begin() + idxInParent);
//         delete leaf;
//     }
//     // Merge with right sibling
//     else if (rightSibling) {
//         leaf->keys.insert(leaf->keys.end(), rightSibling->keys.begin(), rightSibling->keys.end());
//         leaf->values.insert(leaf->values.end(), rightSibling->values.begin(), rightSibling->values.end());
//         leaf->next = rightSibling->next;

//         parent->keys.erase(parent->keys.begin() + idxInParent);
//         parent->child.erase(parent->child.begin() + idxInParent + 1);
//         delete rightSibling;
//     }

//     // If parent becomes empty and is root
//     if (parent == root && root->keys.empty()) {
//         root = root->child[0];
//         delete parent;
//     }
// }

pair<BPlusTreeNode*, BPlusTreeNode*> BPlusTree::searchkeyRange(int key) {
    BPlusTreeNode* first = nullptr;
    BPlusTreeNode* last = nullptr;
    BPlusTreeNode* leaf = findleaf(key);

    while (leaf != nullptr) {
        bool matched = false;
        for (int i = 0; i < leaf->keys.size(); ++i) {
            if (leaf->keys[i] == key) {
                if (!first) first = leaf;
                last = leaf;
                matched = true;
            } else if (leaf->keys[i] > key) {
                return {first, last};
            }
        }
        leaf = leaf->next;
    }

    return {first, last};
}
pair<BPlusTreeNode*, BPlusTreeNode*> BPlusTree::searchLessThanRange(int key) {
    BPlusTreeNode* first = nullptr;
    BPlusTreeNode* last = nullptr;
    BPlusTreeNode* leaf = getLeftmostLeaf();

    while (leaf != nullptr) {
        bool anyMatch = false;
        for (int i = 0; i < leaf->keys.size(); ++i) {
            if (leaf->keys[i] < key) {
                if (!first) first = leaf;
                last = leaf;
                anyMatch = true;
            } else {
                return {first, last};
            }
        }
        if (!anyMatch) break;
        leaf = leaf->next;
    }

    return {first, last};
}
pair<BPlusTreeNode*, BPlusTreeNode*> BPlusTree::searchGreaterThanRange(int key) {
    BPlusTreeNode* first = nullptr;
    BPlusTreeNode* last = nullptr;
    BPlusTreeNode* leaf = findleaf(key);

    while (leaf != nullptr) {
        bool anyMatch = false;
        for (int i = 0; i < leaf->keys.size(); ++i) {
            if (leaf->keys[i] > key) {
                if (!first) first = leaf;
                last = leaf;
                anyMatch = true;
            }
        }
        leaf = leaf->next;
    }

    return {first, last};
}
