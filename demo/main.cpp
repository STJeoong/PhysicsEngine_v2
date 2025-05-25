#include "DemoConfig.h"
#include <iostream>
#include <nlohmann/json.hpp>
#include <fstream>
#include <chrono>
#include <thread>
#include <World.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

using json = nlohmann::json;
DemoConfig config = {};
GLFWwindow* window = nullptr;
static void loadConfig()
{
	std::ifstream file("config.json");
	json j = json::parse(file);
	j.get_to(config);
}
static void saveConfig()
{
	std::ofstream file("config.json");
	json j = config;
	if (file.is_open())
	{
		file << j.dump(4);
		file.close();
	}
}
static void glfwErrorCallback(int error, const char* description)
{
	fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}
static void initGUI()
{
	glfwSetErrorCallback(glfwErrorCallback);
	if (!glfwInit())
		throw std::runtime_error("Failed to initialize GLFW");
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(config.width, config.height, config.program.c_str(), NULL, NULL);
	if (window == NULL)
		throw std::runtime_error("Failed to create GLFW window");
	glfwMakeContextCurrent(window);
	/*if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		throw std::runtime_error("Failed to initialize GLAD");*/
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");
	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
}
static void updateUI()
{
	ImGui::Begin("Tools", nullptr, ImGuiWindowFlags_NoCollapse);
	ImGui::SliderInt("vIter", &config.vIter, 1, 50);
	ImGui::SliderInt("pIter", &config.pIter, 1, 50);
	ImGui::SliderInt("fps", &config.fps, 5, 60);
	ImGui::End();
}
int main()
{
	loadConfig();

	try
	{
		initGUI();

		World world;
		while (!glfwWindowShouldClose(window))
		{
			auto dtMS = std::chrono::milliseconds(1000 / config.fps);
			auto s = std::chrono::high_resolution_clock::now();
			if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
				glfwSetWindowShouldClose(window, true);

			world.update(1.0f / config.fps, config.vIter, config.pIter);

			ImGui_ImplOpenGL3_NewFrame();
			ImGui_ImplGlfw_NewFrame();
			ImGui::NewFrame();
			
			updateUI();
			ImGui::Render();
			int bufferWidth, bufferHeight;
			glfwGetFramebufferSize(window, &bufferWidth, &bufferHeight);
			glViewport(0, 0, bufferWidth, bufferHeight);
			glClear(GL_COLOR_BUFFER_BIT);
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
			glfwSwapBuffers(window);
			glfwPollEvents();
			auto e = std::chrono::high_resolution_clock::now();
			auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(e - s);
			if (dtMS > elapsed)
				std::this_thread::sleep_for(dtMS - elapsed);
		}
	}
	catch (const std::exception& e)
	{
		std::cout << e.what();
	}
	saveConfig();
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}