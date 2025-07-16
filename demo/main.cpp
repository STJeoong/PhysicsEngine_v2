#include <nlohmann/json.hpp>
#include <World.h>
#include <SFML/Graphics.hpp>
#include <Windows.h>
#include <DbgHelp.h>
#include <iostream>
#include <LayerFilter.h>
#include "Demo.h"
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
int main()
{
    SetUnhandledExceptionFilter(createDump);

    sf::View originalView = window.getDefaultView();
    sf::View zoomedView = window.getDefaultView();
    zoomedView.zoom(1.0f / 1.0f);

    LayerFilter::enable(0, 0);
    sf::Font font("arial.ttf");
    sf::Text text(font);
    text.setCharacterSize(48);
    text.setFillColor(sf::Color::White);
    demo1();
    int i = 0;
    std::chrono::milliseconds avg(0);
    auto last = std::chrono::high_resolution_clock::now();
    while (window.isOpen())
    {
        while (auto evt = window.pollEvent())
        {
            if (evt->is<sf::Event::Closed>())
                window.close();
            if (evt->is<sf::Event::KeyPressed>())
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
                case sf::Keyboard::Key::Escape: window.close(); break;
                }
                i = 0;
                avg = std::chrono::milliseconds(0);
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
               i = 0;
               avg = std::chrono::milliseconds(0);
            }
        }
        window.setView(zoomedView);
        window.draw(text);
        window.display();
        last += std::chrono::milliseconds(20);
        last = now;
    }
	return 0;
}