#pragma once

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/dom/canvas.hpp>

#include "Grid.h"

class MeasurementGridWidget : public ftxui::ComponentBase {
public:
    static constexpr int CELL_WIDTH = 4;
    static constexpr int CELL_HEIGHT = 4;

    MeasurementGridWidget(Grid& grid): grid_(grid), canvas_(grid.width * CELL_WIDTH, grid.height * CELL_HEIGHT) {};

    ftxui::Element OnRender() override;

private:
    Grid& grid_;

    ftxui::Canvas canvas_;

    void DrawCell(Point p, ftxui::Color color);
};

std::shared_ptr<MeasurementGridWidget> MeasurementGrid(Grid& gird);