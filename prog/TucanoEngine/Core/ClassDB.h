#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include <iostream>

namespace Tucano {

struct PropertyInfo {
    std::string name;
    std::string type;
    size_t offset;
};

class ClassInfo {
public:
    std::string className;
    std::string baseClassName;
    std::vector<PropertyInfo> properties;
    std::function<void*()> instantiator;
};

// Passo 4: Sistema de Registro (ClassDB)
class ClassDB {
public:
    static ClassDB& Get() {
        static ClassDB instance;
        return instance;
    }

    void RegisterClass(const std::string& name, const std::string& base, std::function<void*()> instantiator) {
        ClassInfo info;
        info.className = name;
        info.baseClassName = base;
        info.instantiator = instantiator;
        classes[name] = info;
        std::cout << "[ClassDB] Registered Class: " << name << " : " << base << "\n";
    }

    void RegisterProperty(const std::string& className, const std::string& propName, const std::string& propType, size_t offset) {
        if (classes.find(className) != classes.end()) {
            PropertyInfo prop{propName, propType, offset};
            classes[className].properties.push_back(prop);
            std::cout << "[ClassDB] Registered Property: " << className << "::" << propName << "\n";
        }
    }

    const ClassInfo* GetClassInfo(const std::string& className) const {
        auto it = classes.find(className);
        if (it != classes.end()) return &it->second;
        return nullptr;
    }

private:
    std::unordered_map<std::string, ClassInfo> classes;
};

// Opcao A: Godot Style Macros
#define TUCANO_CLASS(Name, Base) \
public: \
    static const char* GetClassNameStatic() { return #Name; } \
    virtual const char* GetClassName() const { return #Name; } \
    static void _BindMethods(); \
    typedef Name class_name; \
    typedef Base super_class;

// Usando offsetof se garantido standard-layout ou macro customizada
#define REGISTER_PROPERTY(ClassName, Type, PropName, MemberPtr) \
    Tucano::ClassDB::Get().RegisterProperty(#ClassName, #PropName, #Type, 0)

}
