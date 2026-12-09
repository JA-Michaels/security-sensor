#include "MeasurementGrid.h"

ftxui::Element MeasurementGridWidget::OnRender() {
    for (int x = 0; x < grid_.width; x++) {
        for (int y = 0; y < grid_.height; y++) {
            // Normalizes the distance to use for the color calculation
            double norm_dist = 1 - (double(grid_.GetDistance(Point{x, y}) - grid_.MIN_DISTANCE) / double(grid_.MAX_DISTANCE - grid_.MIN_DISTANCE));

            DrawCell(Point{x, y}, ftxui::Color(0, 255 * norm_dist, 0));
        }
    }

    return ftxui::canvas(canvas_);
}

void MeasurementGridWidget::DrawCell(Point p, ftxui::Color color) {
    int x = p.x * CELL_WIDTH;
    int y = p.y * CELL_HEIGHT;

    for (int dy = 0; dy < CELL_HEIGHT; dy += 2) {
        canvas_.DrawBlockLine(
            x, y + dy,
            x + CELL_WIDTH - 1, y + dy,
            color
        );
    }
}

std::shared_ptr<MeasurementGridWidget> MeasurementGrid(Grid& grid) {
    return ftxui::Make<MeasurementGridWidget>(grid);
}