// Prim O(n^2) senza heap: il grafo e' completo (denso), quindi l'estrazione
// del minimo con una scansione lineare batte la coda con priorita'.
// Memoria O(n): le distanze sono calcolate al volo, senza lista degli archi.
class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<int> key(n, INT_MAX);    // peso minimo per collegare il nodo all'albero
        vector<bool> inTree(n, false);

        key[0] = 0; // radice

        for (int i = 0; i < n; i++) {
            // estrazione del minimo fra i nodi fuori dall'albero
            int best = INT_MAX;
            int u = -1;
            for (int j = 0; j < n; j++) {
                if (!inTree[j] && key[j] < best) {
                    best = key[j];
                    u = j;
                }
            }
            inTree[u] = true;

            // aggiornamento delle chiavi dei nodi fuori dall'albero
            for (int j = 0; j < n; j++) {
                int cost = abs(points[u][0] - points[j][0]) +
                           abs(points[u][1] - points[j][1]);

                if (!inTree[j] && cost < key[j]) {
                    key[j] = cost;
                }
            }
        }

        // la key di un nodo non cambia piu' dopo che il nodo entra nell'albero
        int res = 0;
        for (int i = 0; i < n; i++) {
            res += key[i];
        }
        return res;
    }
};
