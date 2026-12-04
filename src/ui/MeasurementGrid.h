#pragma once

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/canvas.hpp>

class ColorGridWidget : public ftxui::ComponentBase {
public:
    ColorGridWidget(int rows, int cols)
        : canvas_(cols * CELL_WIDTH, rows * CELL_HEIGHT), rows_(rows), columns_(cols){
        for (int r = 0; r < rows; ++r) {
            std::vector<int> row;
            for (int c = 0; c < cols; ++c) {
                row.push_back(MAX_DISTANCE);
            }
            distances_.push_back(row);
        }
    }

    void SetDistance(int row, int col, int distance) {
        // Ignore the set if it is out of bounds
        if (row > rows_ - 1 || row < 0) return;
        if (col > columns_ - 1 || col < 0) return; 

        distances_.at(row).at(col) = distance;

        int x = col * CELL_WIDTH;
        int y = row * CELL_HEIGHT;

        double norm_dist = 1 - (double(distance) / double(MAX_DISTANCE));

        for (int dy = 0; dy < CELL_HEIGHT; dy += 2) {
            canvas_.DrawBlockLine(
                x, y + dy,
                x + CELL_WIDTH - 1, y + dy,
                ftxui::Color(0, 255 * norm_dist, 0)
            );
        }
    }

    int GetDistance(int row, int col) {
        // Ignore the get if it is out of bounds
        if (row > rows_ - 1 || row < 0) return 0;
        if (col > columns_ - 1 || col < 0) return 0; 
    
        return distances_.at(row).at(col);
    }

    ftxui::Element OnRender() override {
        return ftxui::canvas(canvas_);
    }

private:
    static constexpr int CELL_WIDTH = 4;
    static constexpr int CELL_HEIGHT = 4;
    static constexpr int MAX_DISTANCE = 4500;

    std::vector<std::vector<int>> distances_;
    int rows_, columns_;

    ftxui::Canvas canvas_;
};

std::shared_ptr<ColorGridWidget> ColorGrid(int rows, int columns) {
  return ftxui::Make<ColorGridWidget>(rows, columns);
}