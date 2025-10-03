#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

// Huffman tree node
struct Node {
    char ch;
    int freq;
    Node *left, *right;
    
    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

// Comparator for min-heap (priority_queue)
struct compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Recursive function to print Huffman codes in preorder
void preorder(Node* root, string code, unordered_map<char, string>& huffmanCodes) {
    if (!root) return;
    
    // Leaf node -> has a character
    if (!root->left && !root->right) {
        huffmanCodes[root->ch] = code;
    }
    
    preorder(root->left, code + "0", huffmanCodes);
    preorder(root->right, code + "1", huffmanCodes);
}

int main() {
    string S = "abcdef";
    vector<int> freq = {5, 9, 12, 13, 16, 45}; // given frequencies

    // Create a min-heap
    priority_queue<Node*, vector<Node*>, compare> pq;
    
    // Insert all characters into the heap
    for (int i = 0; i < S.size(); i++) {
        pq.push(new Node(S[i], freq[i]));
    }
    
    // Build Huffman Tree
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        
        Node* merged = new Node('$', left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        
        pq.push(merged);
    }
    
    Node* root = pq.top();
    unordered_map<char, string> huffmanCodes;
    
    preorder(root, "", huffmanCodes);
    
    // Print codes in the required order
    for (char c : S) {
        cout << huffmanCodes[c] << " ";
    }
    cout << endl;
    
    return 0;
}
