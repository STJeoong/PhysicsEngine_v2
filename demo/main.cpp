#include <nlohmann/json.hpp>
#include <World.h>
#include <SFML/Graphics.hpp>
#include <Windows.h>
#include <DbgHelp.h>
#include <iostream>
#include <LayerFilter.h>
#include "Demo.h"
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#pragma comment(lib, "DbgHelp.lib")

using json = nlohmann::json;
World* world = nullptr;
sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "2D Physics Engine");

static LONG WINAPI createDump(EXCEPTION_POINTERS* exceptPointers)
{
	HANDLE hFile = CreateFile(L"C:/Users/taejeong/source/repos/PhysicsEngine_v2/demo/x64/dumpfile.dmp", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hFile != INVALID_HANDLE_VALUE)
	{
		MINIDUMP_EXCEPTION_INFORMATION mdei;
		mdei.ThreadId = GetCurrentThreadId();
		mdei.ExceptionPointers = exceptPointers;
		mdei.ClientPointers = FALSE;

		MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpNormal, &mdei, NULL, NULL);

		CloseHandle(hFile);
	}
	return EXCEPTION_EXECUTE_HANDLER;
}
#include <TJP.h>
int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    SetUnhandledExceptionFilter(createDump);
    LayerFilter::enable(0, 0);
    demo1();
    sf::View view = window.getDefaultView();
    sf::Vector2f defaultSize = view.getSize();
    float zoom = 1.0f;

    sf::Vector2i mousePos;
    bool dragging = false;

    sf::Font font("arial.ttf");
    sf::Text text(font, "", 30);
    text.setPosition({ window.getSize().x / 2.0f, 25.0f });
    text.setFillColor(sf::Color::White);
    int i = 0;
    std::chrono::milliseconds avg(0);
    auto last = std::chrono::high_resolution_clock::now();
    while (window.isOpen())
    {
        while (auto evt = window.pollEvent())
        {
            if (evt->is<sf::Event::Closed>())
                window.close();
            else if (evt->is<sf::Event::KeyPressed>())
            {
                auto key = evt->getIf<sf::Event::KeyPressed>();
                switch (key->code)
                {
                case sf::Keyboard::Key::Num1: demo1(); break;
                case sf::Keyboard::Key::Num2: demo2(); break;
                case sf::Keyboard::Key::Num3: demo3(); break;
                case sf::Keyboard::Key::Num4: demo4(); break;
                case sf::Keyboard::Key::Num5: demo5(); break;
                case sf::Keyboard::Key::Num6: demo6(); break;
                case sf::Keyboard::Key::Num7: delete world; world = nullptr; break;
                case sf::Keyboard::Key::Escape: window.close(); break;
                }
                i = 0;
                avg = std::chrono::milliseconds(0);
            }
            else if (evt->is<sf::Event::MouseWheelScrolled>())
            {
                auto wheel = evt->getIf<sf::Event::MouseWheelScrolled>();
                if (wheel->delta > 0.0f)
                    zoom = std::max(0.1f, zoom - 0.1f);
                else
                    zoom += 0.1f;
                view.setSize(defaultSize * zoom);
            }
            else if (evt->is<sf::Event::MouseButtonPressed>())
            {
                auto mouse = evt->getIf<sf::Event::MouseButtonPressed>();
                if (mouse->button == sf::Mouse::Button::Right)
                {
                    dragging = true;
                    mousePos = mouse->position;
                }
            }
            else if (evt->is<sf::Event::MouseButtonReleased>())
            {
                auto mouse = evt->getIf<sf::Event::MouseButtonReleased>();
                if (mouse->button == sf::Mouse::Button::Right)
                    dragging = false;
            }
            else if (evt->is<sf::Event::MouseMoved>() && dragging)
            {
                auto mouse = evt->getIf<sf::Event::MouseMoved>();
                sf::Vector2i curMousePos = mouse->position;
                view.move(sf::Vector2f(mousePos - curMousePos));
                mousePos = curMousePos;
            }
        }
        auto now = std::chrono::high_resolution_clock::now();
        auto dt = std::chrono::duration_cast<std::chrono::milliseconds>(now - last);
        if (dt.count() < 17ll) continue;
        window.clear(sf::Color::Black);
        if (world != nullptr)
        {
            auto s = std::chrono::high_resolution_clock::now();
            world->update(1.0f / 60, 4);
            auto e = std::chrono::high_resolution_clock::now();
            avg += std::chrono::duration_cast<std::chrono::milliseconds>(e - s);
            ++i;
            if (i == 50)
            {
                text.setString(std::format("avg : {}", avg / 50));
                sf::FloatRect rect = text.getLocalBounds();
                text.setOrigin(rect.getCenter());
                i = 0;
                avg = std::chrono::milliseconds(0);
            }
        }
        window.setView(window.getDefaultView()); 
        window.draw(text);
        window.display();

        window.setView(view);
        last += std::chrono::milliseconds(17);
        last = now;
    }
    delete world;
	return 0;
}