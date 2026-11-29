class Solution {
private:
    struct Node {
        int pos;
        int weight;

        friend bool operator<(Node const& n1, Node const& n2) {
            return n1.weight > n2.weight;
        }

        friend std::ostream& operator<<(std::ostream& os, Node const& e) {
            return os << '{' << e.pos << ", '" << e.weight << "'}";
        }
    };

public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<int> d(n+1, INT_MAX);
        vector<bool> b(n+1, false);
        d[0] = 0;

        d[k] = 0;
        b[k] = true;

        std::priority_queue<Node> s;
        s.push(Node{k, 0});

        while (!s.empty()) {
            Node node = s.top();
            s.pop();
            b[node.pos] = false;

            for (int i = 0; i < times.size(); i++) {
                if (times[i][0] != node.pos) {
                    continue;
                }

                int v = times[i][1];
                if (d[node.pos] + times[i][2] < d[v]) {
                    s.push(Node{v, d[node.pos] + times[i][2]});
                    b[v] = true;

                    d[v] = d[node.pos] + times[i][2];
                }
            }
        }

        int max = INT_MIN;
        for (int i = 0; i < d.size(); i++) {
            if (d[i] > max) {
                max = d[i];
            }
        }

        if (max == INT_MAX) return -1;

        return max;
    }
};
