#pragma once

#include "../core/graph.h"
#include "../core/tensor.h"
#include <unordered_map>
#include <vector>
#include <memory>

namespace forge {

/**
 * ExecutionContext: Runtime state during graph execution
 */
class ExecutionContext {
public:
    /**
     * Store intermediate tensor result for a node
     */
    void set_tensor(Node* node, Tensor&& tensor);

    /**
     * Get intermediate tensor for a node
     */
    Tensor* get_tensor(Node* node);

    /**
     * Clear all tensors (cleanup)
     */
    void clear();

private:
    std::unordered_map<Node*, std::unique_ptr<Tensor>> tensors_;
};

/**
 * Executor: Runs compiled graphs with real data flow
 */
class Executor {
public:
    /**
     * Create executor for a compiled graph
     */
    explicit Executor(const Graph& graph);

    /**
     * Run the graph with input data
     *
     * @param input_name Name of input node
     * @param data Raw input data
     * @param size Size of data in bytes
     * @return Output tensor
     */
    Tensor run(const std::string& input_name, void* data, size_t size);

    /**
     * Run graph with named inputs (for multi-input graphs)
     */
    Tensor run(const std::vector<std::pair<std::string, Tensor>>& inputs);

    /**
     * Get execution context (for introspection)
     */
    const ExecutionContext& context() const { return context_; }

private:
    const Graph& graph_;
    ExecutionContext context_;

    /**
     * Execute a single node
     */
    void execute_node(Node* node);

    /**
     * Get input tensors for a node
     */
    std::vector<Tensor*> get_node_inputs(Node* node);
};

} // namespace forge
