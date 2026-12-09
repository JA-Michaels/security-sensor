#include <Grid.h>

Grid::Grid(int width, int height): width(width), height(height), grid_(std::vector(height, std::vector(width, MAX_DISTANCE))) {}

/**
 * Returns the distance at a point in the grid. Will reutrn -1 if the point is out of bounds
 */
int Grid::GetDistance(Point p) {
    if (p.x > width - 1 || p.x < 0) return -1;
    if (p.y > height - 1 || p.y < 0) return -1;

    return grid_[p.y][p.x];
}

void Grid::SetDistance(Point p, int distance) {
    grid_[p.y][p.x] = distance;
}