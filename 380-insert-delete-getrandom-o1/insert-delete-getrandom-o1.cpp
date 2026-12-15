// Insert Delete GetRandom O(1) tramite vettore dinamico + unordered_map valore -> indice.
// Rimozione in O(1) medio scambiando l'elemento con l'ultimo del vettore prima di pop_back().
class RandomizedSet {
private:
    unordered_map<int, int> m;
    vector<int> v;
    std::mt19937 gen;

public:
    RandomizedSet() : m(), v() {
        std::random_device rd;
        std::mt19937 g(rd());
        this->gen = g;
    }

    bool insert(int val) {
        if (m.find(val) != m.end()) {
            return false;
        }

        m.insert({val, static_cast<int>(v.size())});
        v.push_back(val);
        return true;
    }

    bool remove(int val) {
        if (m.find(val) == m.end()) {
            return false;
        }

        int idx = m[val];
        int last = v.back();
        swap(v[idx], v[v.size() - 1]);
        m[last] = idx;
        m.erase(val);
        v.pop_back();
        return true;
    }

    int getRandom() {
        int r = std::uniform_int_distribution<>(
            0, static_cast<int>(v.size()) - 1)(gen);
        return v[r];
    }
};
