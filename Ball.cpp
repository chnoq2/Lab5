#include "Ball.hpp"

Ball::Ball(const Point& center, const Velocity& velocity, const Color& color,
           double radius, bool collidable)
    : center{center}, velocity{velocity}, color{color}, radius{radius},
      collidable{collidable} {}

void Ball::setVelocity(const Velocity& velocity) {
    this->velocity = velocity;
}

Velocity Ball::getVelocity() const {
    return velocity;
}

void Ball::draw(Painter& painter) const {
    painter.draw(center, radius, color);
}

void Ball::setCenter(const Point& center) {
    this->center = center;
}

Point Ball::getCenter() const {
    return center;
}

double Ball::getRadius() const {
    return radius;
}

double Ball::getMass() const {
    constexpr double pi = 3.141592653589793;
    return 4.0 / 3.0 * pi * radius * radius * radius;
}

bool Ball::isCollidable() const {
    return collidable;
}
