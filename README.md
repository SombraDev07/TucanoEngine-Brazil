# Tucano Engine

**Tucano Engine** is a high-performance, open-source 3D game engine and development ecosystem, proudly driven by the Brazilian game development community. Built for scale, power, and flexibility, Tucano Engine aims to empower creators to build anything from indie gems to AAA-quality experiences.

> *Note: Tucano Engine is a hard fork of the acclaimed [Dagor Engine](https://github.com/GaijinEntertainment/DagorEngine) by Gaijin Entertainment. We build upon its incredibly robust core architecture, bringing it forward with a new vision, dedicated tooling, and a modernized ecosystem.*

---

## 🌟 Key Features (Inherited & Evolving)

- **Cutting-Edge Graphics:** Built-in support for modern graphics APIs including Vulkan and DirectX 12.
- **Robust Toolchain:** Highly optimized build system and memory allocation infrastructure capable of supporting massive-scale projects.
- **Advanced Ecosystem:** Integrated support for UI (ImGui), Physics, atmospheric rendering, terrain systems, and complex material pipelines.
- **Multi-Platform:** Designed from the ground up to compile across multiple OS and console architectures.
- **Data-Driven Architecture:** Component-based and ECS-ready design allowing maximum flexibility for game logic and entities.

## 🚀 Getting Started

*(More comprehensive documentation is currently under development as we finalize the hard fork transition).*

### Prerequisites
- **OS:** Windows 10/11 (Linux and macOS support in progress)
- **Compiler:** Visual Studio 2022 (MSVC v143)
- **Build System:** Custom `jam` build system (included in `devtools`)
- **Python 3.x**

### Building the Engine
The engine uses a custom-tailored `jam` build pipeline.

1. Ensure your environment variables and `devtools` are properly configured.
2. Navigate to the core runtime directory:
   ```bash
   cd prog/TucanoEngine/Runtime
   ```
3. Run the compiler:
   ```bash
   jam -d2
   ```

## 🤝 Contributing

We are currently in the foundational stages of structuring the **Tucano Engine** architecture, translating core systems, and designing the new Editor interface. 

If you want to contribute to the future of the Brazilian game development scene, feel free to open Pull Requests, report Issues, and join our discussions.

## 📜 License

Tucano Engine is open-source software. Please refer to the `LICENSE` file for more details regarding distribution and modification rights.
