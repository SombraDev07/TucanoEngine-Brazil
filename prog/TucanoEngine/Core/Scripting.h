#pragma once
#include <string>

namespace Tucano {

// Passo 12: Integracao de Scripting
class ScriptingEngine {
public:
    static void InitializeScriptLanguage() {
        // Inicializa Lua/AngelScript ou C# Mono/CoreCLR
    }

    static void BindClassDB() {
        // Itera sobre ClassDB::Get().classes e expõe as funções C++ para a linguagem de script
    }

    static void HotReloadScripts() {
        // Injeta o novo bytecode/script no ambiente runtime
    }
};

}
