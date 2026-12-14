#pragma once
#include "Painter.h"

class Dust {
  public:
    Dust(const Point& center, const Point& velocity)
        : center{center}, velocity{velocity} {}

    void update(double time) {
        center = center + velocity * time;
        timeLeft -= time;
    }

    bool isExpired() const {
        return timeLeft <= 0.0;
    }

    void draw(Painter& painter) const {
        painter.draw(center, 12.0, Color{1.0, 0.42, 0.08});
    }

  private:
    Point center;
    Point velocity;
    double timeLeft = 0.3;
};
