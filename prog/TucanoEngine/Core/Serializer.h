#pragma once
#include "ClassDB.h"
#include <string>

namespace Tucano {

// Passo 5: Serialização Universal
class Serializer {
public:
    static std::string SerializeObject(void* obj, const std::string& className) {
        const ClassInfo* info = ClassDB::Get().GetClassInfo(className);
        if (!info) return "{}";

        std::string json = "{\n  \"class\": \"" + className + "\",\n  \"properties\": {\n";
        for (const auto& prop : info->properties) {
            json += "    \"" + prop.name + "\": \"<value_placeholder>\",\n";
        }
        json += "  }\n}\n";
        return json;
    }
};

}
