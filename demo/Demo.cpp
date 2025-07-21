#include "Demo.h"
#include <TJP.h>
#include <SFML/Graphics.hpp>
#include "Renderer.h"

extern World* world;

void demo1()
{
    delete world;
    world = new World;
    world->gravity({0.0f, 10.0f});

    Object* floor = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::STATIC;
        floor = world->instantiate<Object>(def, Vec2{400.0f, 330.0f}, 0.0f);
    }
    {
        BoxDef def = {};
        def.halfSize = { 250.0f, 10.0f };
        def.bouncinessThreshold = 50.0f;
        floor->addCollider<BoxCollider>(def);
        Renderer* r = floor->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    Object* floor2 = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::STATIC;
        floor2 = world->instantiate<Object>(def, Vec2{ 430.0f, 310.0f }, 0.0f);
    }
    {
        BoxDef def = {};
        def.halfSize = { 10.0f, 2.0f };
        def.bouncinessThreshold = 50.0f;
        floor2->addCollider<BoxCollider>(def);
        Renderer* r = floor2->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }

    Object* obj = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::DYNAMIC;
        obj = world->instantiate<Object>(def, Vec2{ 405.0f, 300.0f }, 0.0f);
    }
    {
        BoxDef def = {};
        def.halfSize = { 1.0f, 1.0f };
        def.bouncinessThreshold = 0.4f;
        obj->addCollider<BoxCollider>(def);
        Renderer* r = obj->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
        obj->addComponent<ContactDebug>();
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }

    Object* obj2 = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::DYNAMIC;
        obj2 = world->instantiate<Object>(def, Vec2{ 400.0f, 280.0f }, 1.0f);
    }
    {
        BoxDef def = {};
        def.halfSize = { 1.0f, 1.0f };
        def.bouncinessThreshold = 0.4f;
        obj2->addCollider<BoxCollider>(def);
        Renderer* r = obj2->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
        obj2->addComponent<ContactDebug>();
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }

    Object* obj3 = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::DYNAMIC;
        obj3 = world->instantiate<Object>(def, Vec2{ 415.0f, 315.0f }, 0.0f);
    }
    {
        CircleDef def = {};
        def.radius = 1.0f;
        def.bouncinessThreshold = 0.4f;
        obj3->addCollider<CircleCollider>(def);
        obj3->addComponent<ContactDebug>();
        Renderer* r = obj3->addComponent<Renderer>(new sf::CircleShape(1.0f), Vec2(def.radius, def.radius));
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }
    Object* obj4 = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::DYNAMIC;
        obj4 = world->instantiate<Object>(def, Vec2{ 415.0f, 305.5f }, 0.0f);
        //obj4->linearV({ -2.0f,0.0f });
    }
    {
        CircleDef def = {};
        def.radius = 1.0f;
        def.bouncinessThreshold = 0.4f;
        obj4->addCollider<CircleCollider>(def);
        obj4->addComponent<ContactDebug>();
        Renderer* r = obj4->addComponent<Renderer>(new sf::CircleShape(1.0f), Vec2(def.radius, def.radius));
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }
    Object* obj5 = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::DYNAMIC;
        obj5 = world->instantiate<Object>(def, Vec2{ 425.0f, 300.5f }, 0.0f);
        obj5->linearV({ -2.0f,0.0f });
    }
    {
        CircleDef def = {};
        def.radius = 1.0f;
        def.bouncinessThreshold = 0.4f;
        obj5->addCollider<CircleCollider>(def);
        obj5->addComponent<ContactDebug>();
        Renderer* r = obj5->addComponent<Renderer>(new sf::CircleShape(1.0f), Vec2(def.radius, def.radius));
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }
}

void demo2()
{
    delete world;
    world = new World();
    world->gravity({ 0.0f, 10.0f });

    {
        BodyDef bodyDef{};
        BoxDef boxDef{};

        bodyDef.type = BodyType::STATIC;
        boxDef.halfSize = { 250.0f, 10.0f };
        boxDef.bouncinessThreshold = 50.0f;
        Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 400.0f, 355.0f }, 0.0f); // floor
        BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    //g3->moveTo({ 400.0f, 305.0f });
    //g3->moveTo({ 400.0f, 335.0f });

    //Point2D startPoint = { 402.0f, 290.5f };
    Vec2 startPoint = { 355.0f, 340.0f };
    Vec2 dx = { 2.15f, 0.0f };
    Vec2 dy = { 0.0f, 2.25f };
    for (int i = 0; i < 50; ++i)
    {
        Vec2 from = startPoint + Vec2(1.0f, 0.0f) * (float)i;
        for (int j = 0; j < 50 - i; ++j)
        {
            BodyDef bodyDef{};
            BoxDef def;

            bodyDef.type = BodyType::DYNAMIC;
            def.halfSize = { 1.0f,1.0f };
            Object* obj = world->instantiate<Object>(bodyDef, from + dx * (float)j - dy * (float)i, 0.0f);
            obj->addCollider <BoxCollider>(def);
            Renderer* renderer = obj->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
            sf::Color color = sf::Color::Red;
            color.a = 130;
            renderer->fillColor(color);
        }
    }
}
//// circle pyramid
void demo3()
{
    delete world;
    world = new World();
    world->gravity({ 0.0f, 10.0f });

    BodyDef bodyDef = {};
    bodyDef.type = BodyType::STATIC;
    BoxDef def3;
    def3.halfSize = { 250.0f, 10.0f };
    BoxDef def4;
    def4.halfSize = { 1.0f, 250.0f };
    BoxDef def5;
    def5.halfSize = { 1.0f, 250.0f };
    Object* g3 = world->instantiate<Object>(bodyDef, Vec2(400.0f, 335.0f), 0.0f); // floor
    Object* g4 = world->instantiate<Object>(bodyDef, Vec2(420.0f, 155.0f), 0.0f); // floor
    Object* g5 = world->instantiate<Object>(bodyDef, Vec2(360.0f, 155.0f), 0.0f); // floor
    g3->addCollider<BoxCollider>(def3);
    g4->addCollider<BoxCollider>(def4);
    g5->addCollider<BoxCollider>(def5);
    {
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ def3.halfSize.x * 2, def3.halfSize.y * 2 }), def3.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    {
        auto r = g4->addComponent<Renderer>(new sf::RectangleShape({ def4.halfSize.x * 2, def4.halfSize.y * 2 }), def4.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    {
        auto r = g5->addComponent<Renderer>(new sf::RectangleShape({ def5.halfSize.x * 2, def5.halfSize.y * 2 }), def5.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }

    Vec2 startPoint = { 372.0f, 320.5f };
    Vec2 dx = { 2.15f, 0.0f };
    Vec2 dy = { 0.0f, 2.25f };
    for (int i = 0; i < 20; ++i)
    {
        Vec2 from = startPoint + Vec2(1.0f, 0.0f) * (float)i;
        for (int j = 0; j < 20 - i; ++j)
        {
            bodyDef.type = BodyType::DYNAMIC;
            CircleDef def;
            def.radius = 1.0f;
            Object* obj = world->instantiate<Object>(bodyDef, from + dx * (float)j - dy * (float)i, 0.0f);
            obj->addCollider<CircleCollider>(def);
            Renderer* renderer = obj->addComponent<Renderer>(new sf::CircleShape(def.radius), Vec2{ def.radius, def.radius });
            sf::Color color = sf::Color::Red;
            color.a = 130;
            renderer->fillColor(color);
            //obj->moveTo(startPoint + dx * (float)j - dy * (float)i);
        }
    }
}
//// test bounciness (circle)
void demo4()
{
    delete world;
    world = new World();
    world->gravity({ 0.0f, 10.0f });

    BodyDef bodyDef = {};
    bodyDef.type = BodyType::STATIC;
    BoxDef def3;
    def3.halfSize = { 250.0f, 10.0f };
    def3.bouncinessThreshold = 50000.0f;
    Object* g3 = world->instantiate<Object>(bodyDef, Vec2(400.0f, 330.0f), 0.0f); // floor
    BoxCollider* c3 = g3->addCollider<BoxCollider>(def3);
    {
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ def3.halfSize.x * 2, def3.halfSize.y * 2 }), def3.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }

    Vec2 dx = { 3.0f, 0.0f };
    Vec2 from = { 390.0f, 300.0f };
    for (int i = 0; i < 11; ++i)
    {
        bodyDef.type = BodyType::DYNAMIC;
        CircleDef def;
        def.radius = 1.0f;
        def.bounciness = 0.1f * i;
        Object* obj = world->instantiate<Object>(bodyDef, from + dx * (float)i, 0.0f);
        obj->addCollider<CircleCollider>(def);
        Renderer* renderer = obj->addComponent<Renderer>(new sf::CircleShape({ def.radius }), Vec2(def.radius, def.radius));
        sf::Color color = sf::Color::Red;
        color.a = 130;
        renderer->fillColor(color);
    }
}
// large island
void demo5()
{
    delete world;
    world = new World();
    world->gravity({ 0.0f, 10.0f });

    {
        BodyDef bodyDef{};
        BoxDef boxDef{};

        bodyDef.type = BodyType::STATIC;
        boxDef.halfSize = { 250.0f, 10.0f };
        boxDef.bouncinessThreshold = 50.0f;
        Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 400.0f, 395.0f }, 0.0f); // floor
        BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    //g3->moveTo({ 400.0f, 305.0f });
    //g3->moveTo({ 400.0f, 335.0f });

    //Point2D startPoint = { 402.0f, 290.5f };
    Vec2 startPoint = { 315.0f, 384.0f };
    Vec2 dx = { 2.1f, 0.0f };
    Vec2 dy = { 0.0f, 2.0f };
    for (int i = 0; i < 100; ++i)
    {
        Vec2 from = startPoint + Vec2(1.0f, 0.0f) * (float)i;
        for (int j = 0; j < 100 - i; ++j)
        {
            BodyDef bodyDef{};
            BoxDef def;

            bodyDef.type = BodyType::DYNAMIC;
            def.halfSize = { 1.0f,1.0f };
            Object* obj = world->instantiate<Object>(bodyDef, from + dx * (float)j - dy * (float)i, 0.0f);
            obj->addCollider <BoxCollider>(def);
            Renderer* renderer = obj->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
            sf::Color color = sf::Color::Red;
            color.a = 130;
            renderer->fillColor(color);
        }
    }
}
// multi island
void demo6()
{
    delete world;
    world = new World();
    world->gravity({ 0.0f, 10.0f });

    Vec2 dx = { 2.005f, 0.0f };
    Vec2 dy = { 0.0f, 2.005f };
    Vec2 floorDY = { 0.0f, -55.0f };

    for (int m = -1; m < 6; ++m)
    {
        {
            BodyDef bodyDef{};
            BoxDef boxDef{};

            bodyDef.type = BodyType::STATIC;
            boxDef.halfSize = { 250.0f, 5.0f };
            boxDef.bouncinessThreshold = 50.0f;
            Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 380.0f, 420.0f } + floorDY * (float)m, 0.0f); // floor
            BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
            auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
            sf::Color c = sf::Color::Blue;
            c.a = 130;
            r->fillColor(c);
        }

        for (int k = -1; k < 8; ++k)
        {
            Vec2 startPoint = Vec2(225.0f, 411.0f) + floorDY * (float)m + Vec2(45.0f,0.0f) * k;
            for (int i = 0; i < 20; ++i)
            {
                Vec2 from = startPoint + Vec2(1.0f, 0.0f) * (float)i;
                for (int j = 0; j < 20 - i; ++j)
                {
                    BodyDef bodyDef{};
                    BoxDef def;

                    bodyDef.type = BodyType::DYNAMIC;
                    def.halfSize = { 1.0f,1.0f };
                    Object* obj = world->instantiate<Object>(bodyDef, from + dx * (float)j - dy * (float)i, 0.0f);
                    obj->addCollider <BoxCollider>(def);
                    Renderer* renderer = obj->addComponent<Renderer>(new sf::RectangleShape({ def.halfSize.x * 2, def.halfSize.y * 2 }), def.halfSize);
                    sf::Color color = sf::Color::Red;
                    color.a = 130;
                    renderer->fillColor(color);
                }
            }
        }
    }
}