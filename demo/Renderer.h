#pragma once
#include <SFML/Graphics.hpp>
#include <Component.h>
#include <TJP.h>

class ContactDebug : public Component
{
public:
    ContactDebug(Object* obj) : Component(obj) {}
    virtual void start() override;
    virtual void update(float dt) override;
private:
    Collider* _collider = nullptr;
};

class Renderer : public Component
{
public:
    Renderer(Object* obj, sf::Shape* shape, const Vec2& origin) : Component(obj), _shape(shape)
    {
        _shape->setOrigin({ origin.x, origin.y });
    }
    void fillColor(const sf::Color& color)
    {
        _shape->setFillColor(color);
    }
    void outlineColor(const sf::Color& color)
    {
        _shape->setOutlineColor(color);
    }
    void outlineThickness(float t)
    {
        _shape->setOutlineThickness(t);
    }
protected:
    virtual void update(float dt) override;
    virtual void onCollisionEnter(Collision* c, Collider* my, Collider* other) override;
    virtual void onCollisionStay(Collision* c, Collider* my, Collider* other) override;
    virtual void onCollisionExit(Collision* c, Collider* my, Collider* other) override;
private:
    sf::Shape* _shape = nullptr;
};