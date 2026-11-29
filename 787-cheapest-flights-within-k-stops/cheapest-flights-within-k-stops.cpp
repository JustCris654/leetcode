class Solution {
private:
    struct State {
        int city;
        int cost;
        int flights;

        friend bool operator<(State const& n1, State const& n2) {
            return n1.cost > n2.cost;
        }

        friend std::ostream& operator<<(std::ostream& os, State const& e) {
            return os << '{' << e.city << ", " << e.cost << ", " << e.flights
                      << "'}";
        }
    };

public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst,
                         int k) {
        vector<vector<int>> d(n, vector<int>(k + 1, INT_MAX));
        vector<bool> b(n, false);
        std::priority_queue<State> s;
        s.push(State{src, 0, -1});

        while (!s.empty()) {
            State node = s.top();
            s.pop();
            b[node.city] = false;

            for (int i = 0; i < flights.size(); i++) {
                if (flights[i][0] != node.city) {
                    continue;
                }

                int v = flights[i][1];
                if (node.flights < k) {
                    int flightsUsed = node.flights + 1;
                    int cost = node.cost + flights[i][2];

                    if (d[v][flightsUsed] > cost) {
                        d[v][flightsUsed] = cost;
                        if (v != dst) {
                            s.push(State{v, cost, flightsUsed});
                        }
                        b[v] = true;
                    }
                }
            }
        }

        int min = INT_MAX;
        for (auto& el : d[dst]) {
            if (el < min) {
                min = el;
            }
        }

        if (min == INT_MAX)
            return -1;

        return min;
    }
};
