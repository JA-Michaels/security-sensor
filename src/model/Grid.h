#pragma once

#include <vector>

struct Point{
    int x;
    int y;
};

class Grid {
    public:
        int width, height;

        static constexpr int MAX_DISTANCE = 4500;
        static constexpr int MIN_DISTANCE = 20;

        Grid(int width, int height);

        int GetDistance(Point p);
        void SetDistance(Point p, int distance);

        bool operator==(const Grid& other) const = default;
    private:

        std::vector<std::vector<int>> grid_;
};