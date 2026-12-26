// Implement Rand10() Using Rand7() tramite rejection sampling / Las Vegas (cap. 17).
// Mappa due chiamate a rand7() in [0, 48], accetta [0, 39] -> 2.45 chiamate attese, O(1) atteso.
class Solution {
public:
    int rand10() {
        int r, c, idx;

        while (true) {
            r = rand7() - 1;
            c = rand7() - 1;
            idx = r * 7 + c;
            if (idx < 40) {
                return idx % 10 + 1;
            }
        }
    }
};
