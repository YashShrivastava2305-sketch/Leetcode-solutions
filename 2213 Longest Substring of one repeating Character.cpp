class Solution {
public:
    struct Node {
        char leftChar;
        char rightChar;
        int prefix;
        int suffix;
        int longest;
        int len;
    };

    vector<Node> tree;
    string s;

    Node merge(Node a, Node b) {
        Node res;

        res.len = a.len + b.len;
        res.leftChar = a.leftChar;
        res.rightChar = b.rightChar;

        res.prefix = a.prefix;
        res.suffix = b.suffix;

        res.longest = max(a.longest, b.longest);

        if (a.rightChar == b.leftChar) {

            // Join suffix of left part + prefix of right part
            res.longest = max(res.longest, a.suffix + b.prefix);

            // Entire left segment has the same character
            if (a.prefix == a.len) {
                res.prefix = a.len + b.prefix;
            }

            // Entire right segment has the same character
            if (b.suffix == b.len) {
                res.suffix = b.len + a.suffix;
            }
        }

        return res;
    }

    void build(int node, int l, int r) {
        if (l == r) {
            tree[node] = {
                s[l],
                s[l],
                1,
                1,
                1,
                1
            };
            return;
        }

        int mid = l + (r - l) / 2;

        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);

        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int node, int l, int r, int index, char ch) {
        if (l == r) {
            tree[node] = {
                ch,
                ch,
                1,
                1,
                1,
                1
            };
            return;
        }

        int mid = l + (r - l) / 2;

        if (index <= mid) {
            update(node * 2, l, mid, index, ch);
        } else {
            update(node * 2 + 1, mid + 1, r, index, ch);
        }

        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    vector<int> longestRepeating(
        string s,
        string queryCharacters,
        vector<int>& queryIndices
    ) {
        this->s = s;

        int n = s.size();

        tree.resize(4 * n);

        build(1, 0, n - 1);

        vector<int> answer;

        for (int i = 0; i < queryIndices.size(); i++) {

            int index = queryIndices[i];
            char ch = queryCharacters[i];

            s[index] = ch;

            update(1, 0, n - 1, index, ch);

            answer.push_back(tree[1].longest);
        }

        return answer;
    }
};