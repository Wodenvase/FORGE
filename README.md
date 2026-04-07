# FORGE: Fast Orchestration & Runtime Graph Engine

A high-performance C++20 library for building, optimizing, and executing AI pipelines as computation graphs — with zero Python bottlenecks.

## 🎯 Why FORGE?

Most AI pipeline frameworks (LangChain, LlamaIndex) suffer from Python overhead and poor execution control. FORGE turns your AI workflows into compiled, optimized execution graphs running in C++ with minimal latency.

**Before (Python):**
```python
result = llm(retriever(query))  # Slow, unoptimized, hard to parallelize
```

**After (FORGE):**
```cpp
Graph g;
auto input = g.input("query");
auto docs = g.node<Retriever>(input);
auto answer = g.node<LLM>(docs);
auto output = g.node<PostProcess>(answer);

g.compile();  // Optimized, parallelizable
auto result = g.run();
```

## 🚀 Features

- **DAG-Based Execution**: Nodes and edges form an optimized directed acyclic graph
- **Lazy Compilation**: Graphs are validated and optimized before execution
- **Zero-Copy Data Flow**: Efficient memory management using move semantics
- **Plugin System**: Extend with custom nodes for your use cases
- **Financial AI Ready**: Built for low-latency trading & analysis systems

## 📦 Installation

### Build from Source

```bash
# Clone and navigate
git clone <repo>
cd FORGE

# Create build directory
mkdir build && cd build

# Configure and build
cmake -DCMAKE_BUILD_TYPE=Release ..
make

# Run tests
ctest

# Install
sudo make install
```

### Requirements

- C++20 compatible compiler (GCC 11+, Clang 13+, MSVC 2019+)
- CMake 3.20+
- macOS, Linux, or Windows

### Dependencies

FORGE manages dependencies via CMake FetchContent:
- **fmt**: Modern string formatting
- **spdlog**: Fast logging library

These are downloaded automatically during build.

## 🧪 Quick Start

### Basic Example

```cpp
#include <forge.h>

int main() {
    forge::Graph g;

    // Build pipeline
    auto query = g.input("market_query");
    auto retriever = g.node<CustomRetriever>("retriever");
    auto llm = g.node<CustomLLM>("llm");
    auto output = g.output("answer");

    g.connect(query, retriever);
    g.connect(retriever, llm);
    g.connect(llm, output);

    // Compile and inspect
    const auto& plan = g.compile();
    fmt::print("Execution stages: {}\n", plan.stages().size());

    return 0;
}
```

### Run Examples

```bash
# Simple DAG example
./bin/simple_dag

# Financial RAG pipeline structure
./bin/financial_rag
```

## 🏗 Architecture

```
Input
  ↓
Retriever → Embedding
  ↓
LLM Node
  ↓
Formatter
  ↓
Output
```

Each pipeline is compiled into:
- **Execution Plan**: Topologically sorted stages
- **Optimization**: Dead code removal, compatible node merging
- **Memory Layout**: Pre-allocated buffers, zero-copy data flow

## 🔌 API Overview

### Graph Builder

```cpp
forge::Graph g;

// Add nodes
auto* input_node = g.input("query");
auto* processor = g.node<MyProcessor>("processor");
auto* output_node = g.output("result");

// Connect nodes
g.connect(input_node, processor);
g.connect(processor, output_node);

// Compile
const auto& plan = g.compile();
```

### Node Interface

```cpp
class MyProcessor : public forge::Node {
public:
    std::vector<std::string> get_input_names() const override;
    std::string describe() const override;
    void validate() const override;
};
```

### Execution Plan

```cpp
const auto& plan = g.compile();

for (const auto& stage : plan.stages()) {
    fmt::print("Stage with {} nodes\n", stage.nodes.size());
}
```

## 📝 Documentation

- **API.md**: Complete API reference
- **ARCHITECTURE.md**: Design patterns and internals
- **EXAMPLES.md**: More use cases and patterns

## 🧬 Roadmap

- **Phase 1** (Current): Graph structure & compilation
- **Phase 2**: Serial execution engine
- **Phase 3**: Parallel execution (OpenMP, thread pools)
- **Phase 4**: Optimization passes & GPU backend
- **Phase 5**: Python bindings (pybind11)

## 📊 Performance

FORGE is designed for:
- **Low latency**: Compiled execution without Python overhead
- **High throughput**: Parallel node execution
- **Memory efficient**: Zero-copy data flow
- **Production-ready**: Type-safe, validated graphs

Benchmarks coming in Phase 2 (execution engine).

## 🛠 Development

### Build with Tests

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
ctest --verbose
```

### Code Structure

```
src/
  core/         # Graph, Node, Tensor
  compiler/     # Validation, Optimization, Scheduling
  utils/        # Logging, helpers
include/
  forge.h       # Single public header
tests/
  unit/         # Component tests
  integration/  # End-to-end tests
examples/
  simple_dag.cpp
  financial_rag.cpp
```

## 📄 License

MIT License. See LICENSE file.

## 💡 Use Cases

- **Financial AI**: Low-latency market analysis & trading systems
- **RAG Pipelines**: Retrieval-augmented generation workflows
- **Multi-step Reasoning**: LLM chains with tool calling
- **Real-time APIs**: Sub-millisecond AI inference

## 🤝 Contributing

FORGE is under active development. Contributions welcome!

---

**Built by Dipanta Bhattacharyya**
*Making AI systems fast, optimizable, and production-ready.*
