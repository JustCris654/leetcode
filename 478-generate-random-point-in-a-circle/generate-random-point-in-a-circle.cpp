// Generate Random Point in a Circle tramite rejection sampling / Las Vegas (cap. 17).
// Genera punti uniformi nel quadrato circoscritto [cx - r, cx + r] x [cy - r, cy + r] e scarta quelli esterni.
class Solution {
private:
    double cx, cy, r, bbx, bby;
    std::mt19937 gen;
    std::uniform_real_distribution<double> randPointX;
    std::uniform_real_distribution<double> randPointY;

public:
    Solution(double radius, double x_center, double y_center)
        : cx(x_center), cy(y_center), r(radius) {
        bbx = cx + r;
        bby = cy + r;

        std::random_device rd;
        std::mt19937 g(rd());
        this->gen = g;
        this->randPointX = std::uniform_real_distribution<double>(cx - r, bbx);
        this->randPointY = std::uniform_real_distribution<double>(cy - r, bby);
    }

    vector<double> randPoint() {
        while (true) {
            double rx = randPointX(gen);
            double ry = randPointY(gen);

            bool inside =
                (rx - cx) * (rx - cx) + (ry - cy) * (ry - cy) <= r * r;

            if (inside)
                return {rx, ry};
        }
    }
};
