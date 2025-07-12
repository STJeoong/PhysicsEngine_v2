#include "Demo.h"
#include <TJP.h>
#include <SFML/Graphics.hpp>
#include "Renderer.h"

extern World* world;

void demo1()
{
    LayerFilter::enable(0, 0);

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
        Renderer* r = obj4->addComponent<Renderer>(new sf::CircleShape(1.0f), Vec2(def.radius, def.radius));
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }
    Object* obj5 = nullptr;
    {
        BodyDef def = {};
        def.type = BodyType::DYNAMIC;
        obj5 = world->instantiate<Object>(def, Vec2{ 425.0f, 305.5f }, 0.0f);
        obj5->linearV({ -2.0f,0.0f });
    }
    {
        CircleDef def = {};
        def.radius = 1.0f;
        def.bouncinessThreshold = 0.4f;
        obj5->addCollider<CircleCollider>(def);
        Renderer* r = obj5->addComponent<Renderer>(new sf::CircleShape(1.0f), Vec2(def.radius, def.radius));
        sf::Color c = sf::Color::Red;
        c.a = 130;
        r->fillColor(c);
    }
}

//void demo1()
//{
//    delete world;
//    world = new World;
//
//    BoxDef def3;
//    def3.fullSize = { 500.0f, 20.0f };
//    def3.bouncinessThreshold = 50.0f;
//    Object* g3 = world->instantiate<Object>(BodyDef(), Vec2{}, 0.0f); // floor
//    BoxCollider* c3 = g3->addCollider<BoxCollider>(def3);
//    g3->addComponent<Renderder>(new sf::RectangleShape({ def3.fullSize.x, def3.fullSize.y }), def3.halfSize);
//
//    BoxDef def4;
//    def4.halfSize = { 1.0f, 1.0f };
//    //def4.bounciness = 0.4f;
//    GameObject* g4 = World::instantiate();
//    RigidBody2D* rigid4 = g4->addComponent<RigidBody2D>();
//    BoxCollider2D* c4 = g4->addComponent<BoxCollider2D>(def4);
//    g4->addComponent<Renderder>(new sf::RectangleShape({ def4.halfSize.x() * 2, def4.halfSize.y() * 2 }), def4.halfSize);
//
//    BoxDef def5;
//    def5.halfSize = { 1.0f, 1.0f };
//    //def5.bounciness = 0.5f;
//    GameObject* g5 = World::instantiate();
//    RigidBody2D* rigid5 = g5->addComponent<RigidBody2D>();
//    BoxCollider2D* c5 = g5->addComponent<BoxCollider2D>(def5);
//    g5->addComponent<Renderder>(new sf::RectangleShape({ def5.halfSize.x() * 2, def5.halfSize.y() * 2 }), def5.halfSize);
//
//    BoxDef def6;
//    def6.halfSize = { 1.0f, 1.0f };
//    //def6.bounciness = 0.6f;
//    GameObject* g6 = World::instantiate();
//    RigidBody2D* rigid6 = g6->addComponent<RigidBody2D>();
//    BoxCollider2D* c6 = g6->addComponent<BoxCollider2D>(def6);
//    g6->addComponent<Renderder>(new sf::RectangleShape({ def6.halfSize.x() * 2, def6.halfSize.y() * 2 }), def6.halfSize);
//
//    BoxDef def7;
//    def7.halfSize = { 1.0f, 1.0f };
//    //def6.bounciness = 0.6f;
//    GameObject* g7 = World::instantiate();
//    RigidBody2D* rigid7 = g7->addComponent<RigidBody2D>();
//    BoxCollider2D* c7 = g7->addComponent<BoxCollider2D>(def7);
//    g7->addComponent<Renderder>(new sf::RectangleShape({ def7.halfSize.x() * 2, def7.halfSize.y() * 2 }), def7.halfSize);
//
//    BoxDef def8;
//    def8.halfSize = { 1.0f, 1.0f };
//    //def6.bounciness = 0.6f;
//    GameObject* g8 = World::instantiate();
//    RigidBody2D* rigid8 = g8->addComponent<RigidBody2D>();
//    BoxCollider2D* c8 = g8->addComponent<BoxCollider2D>(def8);
//    g8->addComponent<Renderder>(new sf::RectangleShape({ def8.halfSize.x() * 2, def8.halfSize.y() * 2 }), def8.halfSize);
//
//    BoxDef def9;
//    def9.halfSize = { 1.0f, 1.0f };
//    //def6.bounciness = 0.6f;
//    GameObject* g9 = World::instantiate();
//    RigidBody2D* rigid9 = g9->addComponent<RigidBody2D>();
//    BoxCollider2D* c9 = g9->addComponent<BoxCollider2D>(def9);
//    g9->addComponent<Renderder>(new sf::RectangleShape({ def9.halfSize.x() * 2, def9.halfSize.y() * 2 }), def9.halfSize);
//
//    CircleDef def10;
//    def10.radius = 1.0f;
//    GameObject* g10 = World::instantiate();
//    RigidBody2D* rigid10 = g10->addComponent<RigidBody2D>();
//    CircleCollider* c10 = g10->addComponent<CircleCollider>(def10);
//    g10->addComponent<Renderder>(new sf::CircleShape(def10.radius), Vector2D{ def10.radius, def10.radius });
//
//    BoxDef def1;
//    def1.halfSize = { 1.0f, 1.0f };
//    def1.bounciness = 0.4f;
//    GameObject* g1 = World::instantiate();
//    RigidBody2D* rigid1 = g1->addComponent<RigidBody2D>();
//    BoxCollider2D* c1 = g1->addComponent<BoxCollider2D>(def1);
//    g1->addComponent<Renderder>(new sf::RectangleShape({ def1.halfSize.x() * 2, def1.halfSize.y() * 2 }), def1.halfSize);
//    g1->moveTo({ 405.0f, 300.0f });
//    g4->moveTo({ 410.0f, 200.0f });
//    g4->setRotation(0.5f);
//    rigid4->velocity({ 0, 100 });
//    g5->moveTo({ 400.0f, 250.0f });
//    rigid5->angularVelocity(25.1f);
//    g6->moveTo({ 400.0f, 230.0f });
//    rigid6->angularVelocity(-25.1f);
//    g7->moveTo({ 402.0f, 180.0f });
//    g8->moveTo({ 415.0f, 260.0f });
//    g9->moveTo({ 400.0f, 270.0f });
//    g10->moveTo({ 400.5f, 300.0f });
//    g3->moveTo({ 400.0f, 330.0f });
//}
// square pyramid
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
        Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 400.0f, 335.0f }, 0.0f); // floor
        BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    //g3->moveTo({ 400.0f, 305.0f });
    //g3->moveTo({ 400.0f, 335.0f });

    //Point2D startPoint = { 402.0f, 290.5f };
    Vec2 startPoint = { 372.0f, 324.0f };
    Vec2 dx = { 2.15f, 0.0f };
    Vec2 dy = { 0.0f, 2.25f };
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

    {
        BodyDef bodyDef{};
        BoxDef boxDef{};

        bodyDef.type = BodyType::STATIC;
        boxDef.halfSize = { 250.0f, 5.0f };
        boxDef.bouncinessThreshold = 50.0f;
        Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 400.0f, 380.0f }, 0.0f); // floor
        BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }
    //g3->moveTo({ 400.0f, 305.0f });
    //g3->moveTo({ 400.0f, 335.0f });

    //Point2D startPoint = { 402.0f, 290.5f };
    Vec2 dx = { 2.005f, 0.0f };
    Vec2 dy = { 0.0f, 2.005f };
    for (int k = 0; k < 7; ++k)
    {
        Vec2 startPoint = Vec2(270.0f, 370.0f) + Vec2(45.0f,0.0f) * k;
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



    {
        BodyDef bodyDef{};
        BoxDef boxDef{};

        bodyDef.type = BodyType::STATIC;
        boxDef.halfSize = { 250.0f, 5.0f };
        boxDef.bouncinessThreshold = 50.0f;
        Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 400.0f, 325.0f }, 0.0f); // floor
        BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }

    for (int k = 0; k < 7; ++k)
    {
        Vec2 startPoint = Vec2(270.0f, 315.0f) + Vec2(45.0f, 0.0f) * k;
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


    {
        BodyDef bodyDef{};
        BoxDef boxDef{};

        bodyDef.type = BodyType::STATIC;
        boxDef.halfSize = { 250.0f, 5.0f };
        boxDef.bouncinessThreshold = 50.0f;
        Object* g3 = world->instantiate<Object>(bodyDef, Vec2{ 400.0f, 270.0f }, 0.0f); // floor
        BoxCollider* c3 = g3->addCollider<BoxCollider>(boxDef);
        auto r = g3->addComponent<Renderer>(new sf::RectangleShape({ boxDef.halfSize.x * 2, boxDef.halfSize.y * 2 }), boxDef.halfSize);
        sf::Color c = sf::Color::Blue;
        c.a = 130;
        r->fillColor(c);
    }

    for (int k = 0; k < 7; ++k)
    {
        Vec2 startPoint = Vec2(270.0f, 260.0f) + Vec2(45.0f, 0.0f) * k;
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