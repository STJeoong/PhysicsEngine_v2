#include "Renderer.h"
#include "Object.h"
#include <iostream>


extern sf::RenderWindow window;

//void ContactDebug::onCollisionEnter(Collision* c, Collider* my, Collider* other)
//{
//    std::cout << "enter\n";
//    auto contacts = c->contacts();
//    for (int i = 0; i < c->contactSize(); ++i)
//    {
//        Vec2 pA = contacts[i].colliderA()->toWorld(contacts[i].localPA());
//        Vec2 pB = contacts[i].colliderB()->toWorld(contacts[i].localPB());
//        {
//            sf::CircleShape point(0.4f);
//
//            point.setOrigin({ 0.4f,0.4f });
//            point.setFillColor(sf::Color::Red);
//            point.setPosition({ pA.x, pA.y });
//            window.draw(point);
//        }
//        {
//            sf::CircleShape point(0.2f);
//
//            point.setOrigin({ 0.2f,0.2f });
//            point.setFillColor(sf::Color::Green);
//            point.setPosition({ pB.x, pB.y });
//            window.draw(point);
//        }
//    }
//}
//void ContactDebug::onCollisionStay(Collision* c, Collider* my, Collider* other)
//{
//    auto contacts = c->contacts();
//    for (int i = 0; i < c->contactSize(); ++i)
//    {
//        Vec2 pA = contacts[i].colliderA()->toWorld(contacts[i].localPA());
//        Vec2 pB = contacts[i].colliderB()->toWorld(contacts[i].localPB());
//        {
//            sf::CircleShape point(0.4f);
//
//            point.setOrigin({ 0.4f,0.4f });
//            point.setFillColor(sf::Color::Red);
//            point.setPosition({ pA.x, pA.y });
//            window.draw(point);
//        }
//        {
//            sf::CircleShape point(0.2f);
//
//            point.setOrigin({ 0.2f,0.2f });
//            point.setFillColor(sf::Color::Green);
//            point.setPosition({ pB.x, pB.y });
//            window.draw(point);
//        }
//    }
//}
//void ContactDebug::onCollisionExit(Collision* c, Collider* my, Collider* other)
//{
//    std::cout << "exit\n";
//    auto contacts = c->contacts();
//    for (int i = 0; i < c->contactSize(); ++i)
//    {
//        Vec2 pA = contacts[i].colliderA()->toWorld(contacts[i].localPA());
//        Vec2 pB = contacts[i].colliderB()->toWorld(contacts[i].localPB());
//        {
//            sf::CircleShape point(0.4f);
//
//            point.setOrigin({ 0.4f,0.4f });
//            point.setFillColor(sf::Color::Red);
//            point.setPosition({ pA.x, pA.y });
//            window.draw(point);
//        }
//        {
//            sf::CircleShape point(0.2f);
//
//            point.setOrigin({ 0.2f,0.2f });
//            point.setFillColor(sf::Color::Green);
//            point.setPosition({ pB.x, pB.y });
//            window.draw(point);
//        }
//    }
//}





void Renderer::update(float dt)
{
    _shape->setPosition({ _obj.pos().x, _obj.pos().y });
    _shape->setRotation(sf::degrees(_obj.rot() * 180 / 3.141592f));
    window.draw(*_shape);
}