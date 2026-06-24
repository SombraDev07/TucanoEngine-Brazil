#pragma once
#include <string>

#ifdef TOOLS_ENABLED
namespace TucanoEditor {

// Passo 10 e 11: Sandbox e Execucao Separada
class PlayInEditorSandbox {
public:
    static void PlayGame() {
        // Isola o estado do Editor e clona a cena ativa para o Runtime Physics/Audio
    }

    static void PlayGameExternal() {
        // Executa CreateProcess() chamando o executavel TucanoRuntime.exe em modo filho
    }

    static void StopGame() {
        // Destroi a cena paralela do jogo e devolve o controle ao Editor
    }
};

}
#endif
