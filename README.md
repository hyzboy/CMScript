# CMScript

CMScript is a multi-backend scripting system supporting multiple virtual machine implementations.

## Features

### DevilVM (DevilScript)
Custom scripting virtual machine with:
- C-like language with mandatory `package` headers, `import`, and `public` visibility
- Two-phase compilation (`Compiler.AddSource` → `BuildProgram`), pure-bytecode execution
- Compiler/VM build separation (`devil_compiler` / `devil_vm`) and the `devilc` CLI (`.ds` → `.dbc`)
- Typed native function binding, host global mapping, and VM state save/restore

See [DevilScript Language & Runtime Reference](docs/DevilScript.md).

### WASM VM (New!)
WebAssembly virtual machine support with unified interface:
- **WAMR** (WebAssembly Micro Runtime) - Lightweight runtime for embedded systems
- **WasmEdge** - High-performance runtime for edge computing
- Unified C++ API for both runtimes
- Support for standard WASM modules

## Project Structure

```
CMScript/
├── inc/hgl/          - Public headers
│   ├── devil/        - DevilVM headers
│   └── wasm/         - WASM VM headers
├── src/              - Source code
│   ├── DevilVM/      - DevilVM implementation
│   └── WasmVM/       - WASM VM implementation
├── examples/         - Example programs
└── third_party/      - External dependencies (submodules)
    ├── wasm-micro-runtime/  - WAMR
    └── WasmEdge/            - WasmEdge
```

## Building

### Requirements
- CMake 3.20+
- C++20 compiler
- Git

### Clone and Build

```bash
# Clone with submodules
git clone --recursive https://github.com/hyzboy/CMScript.git
cd CMScript

# Or initialize submodules after clone
git submodule update --init --recursive

# Configure and build
mkdir build && cd build
cmake ..
cmake --build .
```

### Build Options

- `CMSCRIPT_ENABLE_DEVIL=ON/OFF` - Enable DevilScript backend (default: ON)
- `CMSCRIPT_ENABLE_WASM=ON/OFF` - Enable WASM VM backend (default: ON)
- `CMSCRIPT_ENABLE_WAMR=ON/OFF` - Enable WAMR runtime (default: ON)
- `CMSCRIPT_ENABLE_WASMEDGE=ON/OFF` - Enable WasmEdge runtime (default: ON)

Example:
```bash
cmake -DCMSCRIPT_ENABLE_WAMR=ON -DCMSCRIPT_ENABLE_WASMEDGE=OFF ..
```

## Usage Examples

### DevilVM Example

```cpp
#include <hgl/devil/DevilRuntime.h>

// Compile: package game; public int add(int a,int b){ return a+b; }
hgl::devil::Compiler compiler;
compiler.AddSource(src, len, "game.ds");
hgl::devil::Program program;
compiler.BuildProgram(program);

// Run (pure bytecode)
hgl::devil::VM vm;
vm.Load(program);
hgl::devil::Context *ctx = vm.CreateContext();
auto r = ctx->Call("game::add", {
    hgl::devil::AstValue::MakeInt(1),
    hgl::devil::AstValue::MakeInt(2),
});
delete ctx;
```

Compile offline with `devilc -o game.dbc game.ds`, then load the `.dbc` in a VM-only
program (link `devil_vm` only). See `examples/DevilVMOnlyLoad.cpp`.

### WASM VM Example

```cpp
#include <hgl/wasm/WasmVM.h>

// Initialize and use WAMR
hgl::wasm::InitializeVM(hgl::wasm::VMType::WAMR);
auto module = hgl::wasm::CreateWasmModule(hgl::wasm::VMType::WAMR);
module->LoadFromFile("example.wasm");

auto context = hgl::wasm::CreateWasmContext(hgl::wasm::VMType::WAMR);
context->Instantiate(module);
context->CallFunction("exported_function");

hgl::wasm::CleanupVM(hgl::wasm::VMType::WAMR);
```

See `examples/` directory for more examples.

## Documentation

- [DevilScript Language & Runtime Reference](docs/DevilScript.md) - language, bytecode/state formats, C++ API, devilc, build targets
- [WASM VM Documentation](src/WasmVM/README.md)
- [WASI-SDK Usage Guide](docs/WASI_SDK_GUIDE.md) - Complete guide for compiling C/C++ to .wasm and .aot
- [WASI-SDK Quick Reference](docs/WASI_SDK_QUICK_REFERENCE.md) - Quick commands and examples
- [WASM Examples](examples/wasm/README.md)

## Compiling C/C++ to WebAssembly

CMScript includes scripts and documentation for compiling C/C++ code to WebAssembly:

### Quick Start

```bash
# 1. Download WASI-SDK
scripts/download_wasi_sdk.sh

# 2. Compile C to .wasm
scripts/compile_to_wasm.sh examples/wasm/add.c build/add.wasm

# 3. (Optional) Compile .wasm to .aot for better performance
scripts/compile_to_aot.sh build/add.wasm build/add.aot
```

See [WASI-SDK Usage Guide](docs/WASI_SDK_GUIDE.md) for detailed instructions.

## License

This project follows the licensing of its components:
- CMScript code: (See LICENSE file)
- WAMR: Apache-2.0 with LLVM exception
- WasmEdge: Apache-2.0
