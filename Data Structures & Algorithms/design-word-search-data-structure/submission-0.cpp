class WordDictionary {
private:
    struct Node {
        array<Node*, 26> children{};
        bool isEnd = false;
    };

    Node* root;

    bool dfs(const string& word, int i, Node* curr) {
        if (i == word.size()) {
            return curr->isEnd;
        }

        char c = word[i];
        if (c == '.') {
            for (Node* child : curr->children) {
                if (child != nullptr && dfs(word, i + 1, child)) {
                    return true;
                }
            }
            return false;
        }

        int idx = c - 'a';
        if (curr->children[idx] == nullptr) {
            return false;
        }
        return dfs(word, i + 1, curr->children[idx]);
    }

public:
    WordDictionary() {
        root = new Node();
    }

    void addWord(string word) {
        Node* curr = root;
        for (char c : word) {
            int idx = c - 'a';
            if (curr->children[idx] == nullptr) {
                curr->children[idx] = new Node();
            }
            curr = curr->children[idx];
        }
        curr->isEnd = true;
    }

    bool search(string word) {
        return dfs(word, 0, root);
    }
};