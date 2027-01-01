// Gas Station tramite algoritmo greedy in una singola scansione.
// Tempo O(n), spazio O(1).
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int g = accumulate(gas.begin(), gas.end(), 0);
        int c = accumulate(cost.begin(), cost.end(), 0);

        if (c > g) {
            return -1;
        }

        int sum = 0;
        int cur = 0;
        for (int i = 0; i < static_cast<int>(gas.size()); i++) {
            int diff = gas[i] - cost[i];

            if (diff < 0) {
                sum += diff;
            } else {
                if (sum < 0) {
                    cur = i;
                    sum = diff;
                } else {
                    sum += diff;
                }
            }
        }

        return cur;
    }
};
