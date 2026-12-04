class Solution {
    struct TrieNode {
        std::array<int, 26> next{}; 
        int word_idx = -1;          
        int refs = 0;               };

    static constexpr std::array<std::pair<int, int>, 4> kDirs{{
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    }};

    std::vector<TrieNode> trie;

    void insert(const std::string& word, int idx) {
        int curr = 0;
        ++trie[curr].refs;
        for (char ch : word) {
            int c = ch - 'a';
            if (trie[curr].next[c] == 0) {
                trie[curr].next[c] = static_cast<int>(trie.size());
                trie.emplace_back();
            }
            curr = trie[curr].next[c];
            ++trie[curr].refs;
        }
        trie[curr].word_idx = idx;
    }

    int dfs(std::vector<std::vector<char>>& board, int r, int c, int node,
            const std::vector<std::string>& words, std::vector<std::string>& result) {
        char ch = board[r][c];
        int next_node = trie[node].next[ch - 'a'];
        if (next_node == 0 || trie[next_node].refs == 0) return 0;

        int found = 0;
        if (trie[next_node].word_idx != -1) {
            result.push_back(words[trie[next_node].word_idx]);
            trie[next_node].word_idx = -1; 
            ++found;
        }

        if (found < trie[next_node].refs) {
            board[r][c] = '#';
            const int rows = static_cast<int>(board.size());
            const int cols = static_cast<int>(board[0].size());

            for (const auto& [dr, dc] : kDirs) {
                int nr = r + dr;
                int nc = c + dc;
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && board[nr][nc] != '#') {
                    found += dfs(board, nr, nc, next_node, words, result);
                    if (found == trie[next_node].refs) break;
                }
            }
            board[r][c] = ch;
        }

        trie[next_node].refs -= found; 
        return found;
    }

public:
    std::vector<std::string> findWords(std::vector<std::vector<char>>& board,
                                       std::vector<std::string>& words) {
        trie.clear();
        trie.emplace_back(); 

        for (int i = 0; i < static_cast<int>(words.size()); ++i) {
            insert(words[i], i);
        }

        std::vector<std::string> result;
        const int rows = static_cast<int>(board.size());
        const int cols = static_cast<int>(board[0].size());

        for (int r = 0; r < rows && trie[0].refs > 0; ++r) {
            for (int c = 0; c < cols && trie[0].refs > 0; ++c) {
                trie[0].refs -= dfs(board, r, c, 0, words, result);
            }
        }
        return result;
    }
};