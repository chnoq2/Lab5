#include "World.h"
#include "Painter.h"
#include <fstream>
#include <stdexcept>

// Длительность одного тика симуляции.
// Подробнее см. update()
// Изменять не следует
static constexpr double timePerTick = 0.001;

/**
 * Конструирует объект мира для симуляции
 * @param worldFilePath путь к файлу модели мира
 */
// читает границы и создаёт шар из каждой полной записи файла модели
World::World(const std::string& worldFilePath) : physics{timePerTick} {

    std::ifstream stream(worldFilePath);
    if (!stream) {
        throw std::runtime_error("Cannot open model: " + worldFilePath);
    }
    if (!(stream >> topLeft >> bottomRight)) {
        throw std::runtime_error("Invalid world bounds: " + worldFilePath);
    }
    physics.setWorldBox(topLeft, bottomRight);

    Point center;
    Point velocityVector;
    Color color;
    double radius;
    bool isCollidable;

    stream >> std::boolalpha;
    while (stream >> center >> velocityVector >> color >> radius >> isCollidable) {
        Ball ball(center, Velocity{velocityVector}, color, radius, isCollidable);
        balls.push_back(ball);
    }
}

/// @brief Отображает состояние мира
// после шаров рисует частицы столкновений
void World::show(Painter& painter) const {
    // Рисуем белый прямоугольник, отображающий границу
    // мира
    painter.draw(topLeft, bottomRight, Color(1, 1, 1));

    // Вызываем отрисовку каждого шара
    for (const Ball& ball : balls) {
        ball.draw(painter);
    }
    for (const Dust& particle : dust) {
        particle.draw(painter);
    }
}

/// @brief Обновляет состояние мира
// передаёт в физический движок вектор частиц вместе с шарами
void World::update(double time) {
    /**
     * В реальном мире время течет непрерывно. Однако
     * компьютеры дискретны по своей природе. Поэтому
     * симуляцию взаимодействия шаров выполняем дискретными
     * "тиками". Т.е. если с момента прошлой симуляции
     * прошло time секунд, time / timePerTick раз обновляем
     * состояние мира. Каждое такое обновление - тик -
     * в physics.update() перемещаем шары и обрабатываем
     * коллизии - ситуации, когда в результате перемещения
     * один шар пересекается с другим или с границей мира.
     * В общем случае время не делится нацело на
     * длительность тика, сохраняем остаток в restTime
     * и обрабатываем на следующей итерации.
     */

    // учитываем остаток времени, который мы не "доработали" при прошлом update
    time += restTime;
    const auto ticks = static_cast<size_t>(std::floor(time / timePerTick));
    restTime = time - double(ticks) * timePerTick;

    physics.update(balls, dust, ticks);
}

// обновляет частицы отдельно после остановки шаров
void World::updateDust(double time) {
    Physics::updateDust(dust, time);
}
