#include "GlwfBackendIntegration.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "imgui.h"

void Umbrella::GLWF_BackendIntegration::Init()
{
    if (!glfwInit())
        return;

    const char* glsl_version = "#version 330";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // Required on Mac
#endif

    // Create window with graphics context
    _window = glfwCreateWindow(_width, _height, _windowName.c_str(), nullptr, nullptr);
    if (_window == nullptr)
    {
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(_window);
    glfwSwapInterval(1); // Enable vsync
    Log::Msg("int game");

    // Initialize GLAD loader
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        Log::MsgError("Failed to initialize GLAD");
        return;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(_window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

void Umbrella::GLWF_BackendIntegration::Update()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Render();
    glfwPollEvents();
    int display_w, display_h;
    glfwGetFramebufferSize(_window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
}

void Umbrella::GLWF_BackendIntegration::Close()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(_window);
    glfwTerminate();
}

bool Umbrella::GLWF_BackendIntegration::IsRunning()
{
    return !glfwWindowShouldClose(_window);
}

void Umbrella::GLWF_BackendIntegration::SetSize(int wight, int height)
{
}

void Umbrella::GLWF_BackendIntegration::SetWindowName(const std::string text)
{
    glfwSetWindowTitle(_window, text.c_str());
}

float Umbrella::GLWF_BackendIntegration::GetTime()
{
    return (float)glfwGetTime();
}

void Umbrella::GLWF_BackendIntegration::ClearScreen()
{
    glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(_window);
}
