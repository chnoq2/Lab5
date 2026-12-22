#include "Physics.h"
#include <algorithm>

double dot(const Point& lhs, const Point& rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

Physics::Physics(double timePerTick) : timePerTick{timePerTick} {}

void Physics::setWorldBox(const Point& topLeft, const Point& bottomRight) {
    this->topLeft = topLeft;
    this->bottomRight = bottomRight;
}

// на каждом тике обновляет частицы вместе с шарами
void Physics::update(std::vector<Ball>& balls, std::vector<Dust>& dust,  const size_t ticks) const {
    for (size_t i = 0; i < ticks; ++i) {
        updateDust(dust, timePerTick);
        move(balls);
        collideWithBox(balls);
        collideBalls(balls, dust);
    }
}

// перемещает частицы и удаляет те, у которых истекло время жизни
void Physics::updateDust(std::vector<Dust>& dust, double time) {
    for (Dust& particle : dust) {
        particle.update(time);
    }
    const auto expired = std::remove_if(dust.begin(), dust.end(), [](const Dust& particle) {
            return particle.isExpired();
        });
    dust.erase(expired, dust.end());
}

// проверяет столкновение пары, только если оба шара участвуют в столкновениях
void Physics::collideBalls(std::vector<Ball>& balls, std::vector<Dust>& dust) const {
    for (auto a = balls.begin(); a != balls.end(); ++a) {
        if (!a->isCollidable()) {
            continue;
        }
        for (auto b = std::next(a); b != balls.end(); ++b) {
            if (!b->isCollidable()) {
                continue;
            }
            const double distanceBetweenCenters2 =
                distance2(a->getCenter(), b->getCenter());
            const double collisionDistance = a->getRadius() + b->getRadius();
            const double collisionDistance2 =
                collisionDistance * collisionDistance;

            if (distanceBetweenCenters2 < collisionDistance2) {
                processCollision(*a, *b, distanceBetweenCenters2, dust);
            }
        }
    }
}

// пропускает шары с отключёнными столкновениями при проверке стенок
void Physics::collideWithBox(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        if (!ball.isCollidable()) {
            continue;
        }
        const Point p = ball.getCenter();
        const double r = ball.getRadius();
        
        auto isOutOfRange = [](double v, double lo, double hi) {
            return v < lo || v > hi;
        };

        if (isOutOfRange(p.x, topLeft.x + r, bottomRight.x - r)) {
            Point vector = ball.getVelocity().vector();
            vector.x = -vector.x;
            ball.setVelocity(vector);
        } else if (isOutOfRange(p.y, topLeft.y + r, bottomRight.y - r)) {
            Point vector = ball.getVelocity().vector();
            vector.y = -vector.y;
            ball.setVelocity(vector);
        }
    }
}

void Physics::move(std::vector<Ball>& balls) const {
    for (Ball& ball : balls) {
        Point newPos =
            ball.getCenter() + ball.getVelocity().vector() * timePerTick;
        ball.setCenter(newPos);
    }
}

// при сближении шаров создаёт восемь частиц в точке контакта
void Physics::processCollision(Ball& a, Ball& b, double distanceBetweenCenters2, std::vector<Dust>& dust) const {
    const Point normal = (b.getCenter() - a.getCenter()) / std::sqrt(distanceBetweenCenters2);

    const Point aV = a.getVelocity().vector();
    const Point bV = b.getVelocity().vector();

    const double p = 2 * (dot(aV, normal) - dot(bV, normal)) / (a.getMass() + b.getMass());

    a.setVelocity(Velocity(aV - normal * p * a.getMass()));
    b.setVelocity(Velocity(bV + normal * p * b.getMass()));

    if (p > 0.0) {
        const Point contact = a.getCenter() + normal * a.getRadius();
        constexpr int particleCount = 8;
        constexpr double fullTurn = 6.283185307179586;
        constexpr double particleSpeed = 450.0;
        for (int i = 0; i < particleCount; ++i) {
            const double angle = i * fullTurn / particleCount;
            dust.emplace_back(contact, Velocity{particleSpeed, angle}.vector());
        }
    }
}
