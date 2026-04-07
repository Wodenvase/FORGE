#pragma once

#include "types.h"
#include "tensor.h"
#include <string>
#include <vector>
#include <memory>

namespace forge {

/**
 * Node: Base class for all computation units in the graph
 *
 * Every pipeline component (Retriever, LLM, Formatter, etc) is a Node subclass.
 * Nodes define:
 *  - Metadata (name, type, input/output relationships)
 *  - Validation logic (compatible with neighbors)
 *  - Execution behavior (Phase 2+)
 */
class Node {
public:
    // ========================================================================
    // Constructors & Destruction
    // ========================================================================

    /**
     * Create a node with name and type
     */
    explicit Node(const std::string& name, NodeType type);

    /**
     * Virtual destructor for proper polymorphic cleanup
     */
    virtual ~Node() = default;

    // ========================================================================
    // Metadata Access
    // ========================================================================

    /**
     * Get unique node ID
     */
    NodeID id() const { return id_; }

    /**
     * Get human-readable node name
     */
    const std::string& name() const { return name_; }

    /**
     * Get node type classification
     */
    NodeType type() const { return type_; }

    /**
     * Get input nodes (predecessors in the DAG)
     */
    const std::vector<Node*>& inputs() const { return inputs_; }

    /**
     * Get output nodes (successors in the DAG)
     */
    const std::vector<Node*>& outputs() const { return outputs_; }

    /**
     * Get expected number of inputs
     */
    virtual size_t input_arity() const { return 0; }

    /**
     * Get expected number of outputs
     */
    virtual size_t output_arity() const { return 0; }

    // ========================================================================
    // Virtual Methods (To be Overridden)
    // ========================================================================

    /**
     * Get names of expected inputs (for documentation and validation)
     *
     * Example: {"query", "context"} for a node that takes query and context
     */
    virtual std::vector<std::string> get_input_names() const = 0;

    /**
     * Get human-readable description of this node
     *
     * Example: "Retrieves documents from vector database"
     */
    virtual std::string describe() const = 0;

    /**
     * Validate node configuration and inputs
     *
     * Called by Graph::compile() to ensure consistency.
     * Should throw std::runtime_error if validation fails.
     */
    virtual void validate() const {}

    /**
     * Get expected data type of outputs (Phase 2+)
     *
     * Used for type checking during compilation.
     * Default: UNKNOWN (permissive)
     */
    virtual DataType output_type() const { return DataType::UNKNOWN; }

    /**
     * Execute node with input tensors (Phase 2+)
     *
     * Override this for custom computation logic.
     * Default: pass-through for simple nodes
     */
    virtual Tensor forward(const std::vector<Tensor*>& inputs) {
        if (inputs.empty()) {
            return Tensor();
        }
        return inputs[0]->clone();
    }

    // ========================================================================
    // Internal Methods (Called by Graph)
    // ========================================================================

    /**
     * Add an input connection (called by Graph::connect)
     */
    void add_input(Node* node);

    /**
     * Add an output connection (called by Graph::connect)
     */
    void add_output(Node* node);

    /**
     * Get debugging information
     */
    std::string debug_info() const;

private:
    NodeID id_;
    std::string name_;
    NodeType type_;
    std::vector<Node*> inputs_;
    std::vector<Node*> outputs_;

    // Internal counter for generating unique IDs
    static uint64_t next_id_;
};

// ============================================================================
// Built-in Node Types
// ============================================================================

/**
 * InputNode: Entry point for data into the graph
 */
class InputNode : public Node {
public:
    explicit InputNode(const std::string& name);

    std::vector<std::string> get_input_names() const override { return {}; }
    std::string describe() const override { return "Graph input"; }
    size_t output_arity() const override { return 1; }
};

/**
 * OutputNode: Exit point for results from the graph
 */
class OutputNode : public Node {
public:
    explicit OutputNode(const std::string& name);

    std::vector<std::string> get_input_names() const override { return {"result"}; }
    std::string describe() const override { return "Graph output"; }
    size_t input_arity() const override { return 1; }
};

} // namespace forge
