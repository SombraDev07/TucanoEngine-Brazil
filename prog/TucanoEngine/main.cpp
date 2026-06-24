#include <iostream>
#include <string>
#include <vector>

// Forward declarations for Engine subsystems
namespace Tucano {
    void InitEngineCore();
    void RunGameLoop(const std::string& projectPath);
    void ShutdownEngineCore();
}

#ifdef TOOLS_ENABLED
namespace TucanoEditor {
    void InitEditorWindows();
    void RunEditorLoop(const std::string& projectPath);
    void ShutdownEditorWindows();
}
#endif

int main(int argc, char** argv) {
    std::vector<std::string> args(argv, argv + argc);
    std::string projectPath = "";
    bool isEditorMode = false;

    // Passo 3: Ciclo de Vida Duplo - Parse command line
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "-project" && i + 1 < args.size()) {
            projectPath = args[i + 1];
        }
#ifdef TOOLS_ENABLED
        // In the tools build, we can pass a specific flag to force editor mode, 
        // or default to editor if no game is specified to run directly.
        // For Godot style, the editor executable running without a direct scene or project might open the project manager.
        if (args[i] == "-editor") {
            isEditorMode = true;
        }
#endif
    }

#ifdef TOOLS_ENABLED
    // If it's a tools build and they didn't specifically ask for game runtime, we boot the editor.
    // In a real scenario, running the editor exe with a project might boot the game if we pass -game.
    isEditorMode = true; 
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "-game") {
            isEditorMode = false;
        }
    }
#endif

    // Passo 1 & 2: Isolamento. Engine Core initializes regardless.
    Tucano::InitEngineCore();

#ifdef TOOLS_ENABLED
    if (isEditorMode) {
        std::cout << "[Tucano] Booting Editor Mode...\n";
        TucanoEditor::InitEditorWindows();
        TucanoEditor::RunEditorLoop(projectPath);
        TucanoEditor::ShutdownEditorWindows();
    } else {
        std::cout << "[Tucano] Booting Game from Editor Build...\n";
        Tucano::RunGameLoop(projectPath);
    }
#else
    // Runtime build has no concept of Editor
    std::cout << "[Tucano] Booting Pure Game Runtime...\n";
    Tucano::RunGameLoop(projectPath);
#endif

    Tucano::ShutdownEngineCore();

    return 0;
}

#ifdef _WIN32
#include <windows.h>
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    return main(__argc, __argv);
}
#endif

// Dummy Implementations to allow compilation
namespace Tucano {
    void InitEngineCore() { std::cout << "Engine Core Initialized.\n"; }
    void RunGameLoop(const std::string& projectPath) { std::cout << "Running Game: " << projectPath << "\n"; }
    void ShutdownEngineCore() { std::cout << "Engine Core Shutdown.\n"; }
}

#ifdef TOOLS_ENABLED
namespace TucanoEditor {
    void InitEditorWindows() { std::cout << "Editor Windows Initialized.\n"; }
    void RunEditorLoop(const std::string& projectPath) { std::cout << "Running Editor for: " << projectPath << "\n"; }
    void ShutdownEditorWindows() { std::cout << "Editor Windows Shutdown.\n"; }
}
#endif
