
class BPlusTreeNode {
    public:
        bool isLeaf;
        vector<int> keys;
        vector<BPlusTreeNode*> child; // for internal nodes
        vector<int> values;           // for leaf nodes
        BPlusTreeNode* next;             // leaf-level linkage
    
        BPlusTreeNode(bool leaf) {
            isLeaf = leaf;
            next = nullptr;
        }
    };
    
class BPlusTree{
    BPlusTreeNode* root;
    int maxkeys;
public:
    BPlusTree(int _t) {
        maxkeys = _t;
        root = new BPlusTreeNode(true);
    }
    void insertkey(int key,int value);
    void deletekey(int key);
    vector<int> searchkey(int key);
    void printtree();
    BPlusTreeNode* findleaf(int key);
    void printTree();
    BPlusTreeNode* getLeftmostLeaf();
    vector<int> searchLessThan(int key);
    vector<int> searchGreaterThan(int key);
    void clear();
    void clearRecursive(BPlusTreeNode* x);
    pair<BPlusTreeNode*, BPlusTreeNode*> searchGreaterThanRange(int key);
    pair<BPlusTreeNode*, BPlusTreeNode*> searchLessThanRange(int key);
    pair<BPlusTreeNode*, BPlusTreeNode*> searchkeyRange(int key);
private:
    void _insertInternal(int key, BPlusTreeNode* parent, BPlusTreeNode* child);
};  