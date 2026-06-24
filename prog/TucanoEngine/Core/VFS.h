#pragma once
#include <string>

namespace Tucano {

// Passo 8 e 9: VFS e Hot-Reloading
class VFS {
public:
    static void Mount(const std::string& path) {
        // Pseudo-code para montar o diretorio do projeto virtualmente
    }

    static void StartWatcher(const std::string& path) {
        // Pseudo-code: Inicia thread que observa ReadDirectoryChangesW
    }

    static void RegisterFileChangeCallback(void (*callback)(const std::string&)) {
        // Registra callback para destuir e recarregar recursos na RAM
    }
};

}
