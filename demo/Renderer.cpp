#include "Renderer.h"

extern sf::RenderWindow window;

void ContactDebug::start()
{
}
void ContactDebug::update(float dt)
{
}



void Renderer::update(float dt)
{
    _shape->setPosition({ _obj.pos().x, _obj.pos().y });
    _shape->setRotation(sf::degrees(_obj.rot() * 180 / 3.141592f));
    window.draw(*_shape);
}