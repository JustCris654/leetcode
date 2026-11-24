class Solution {
private:
    struct gt {
        inline bool operator()(const vector<int>& int1,
                               const vector<int>& int2) const {
            return (int1[1] > int2[1]);
        }
    };

public:
    int maximumUnits(vector<vector<int>>& boxTypes, int truckSize) {
        sort(boxTypes.begin(), boxTypes.end(), gt());

        int res = 0;
        int cap = 0;
        for (std::size_t i = 0; i < boxTypes.size(); i++) {
            int reach = cap + boxTypes[i][0];
            if (reach <= truckSize) {
                res += boxTypes[i][0] * boxTypes[i][1];

                if (reach == truckSize)
                    return res;
                cap += boxTypes[i][0];
            } else {
                int toAdd = boxTypes[i][0] - (reach - truckSize);
                res += toAdd * boxTypes[i][1];
                return res;
            }
        }

        return res;
    }
};
