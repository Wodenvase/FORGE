#pragma once

#include "node.h"
#include "types.h"
#include <vector>
#include <memory>
#include <unordered_map>

namespace forge {

// Forward declaration
class ExecutionPlan;

/**
 * Edge: Connection between two nodes in the DAG
 */
struct Edge {
    Node* from;
    Node* to;
};

/**
 * Graph: Directed Acyclic Graph representation of an AI pipeline
 *
 * The Graph class manages:
 *  - Node creation and ownership
 *  - Edge connections between nodes
 *  - Graph validation (acyclic, connected)
 *  - Compilation to execution plan
 */
class Graph {
public:
    // ========================================================================
    // Constructors
    // ========================================================================

    /**
     * Create an empty graph
     */
    Graph();

    /**
     * Destructor
     */
    ~Graph() = default;

    /**
     * Graphs are non-copyable to maintain node ownership
     */
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    /**
     * Graphs are non-movable to maintain node ownership
     */
    Graph(Graph&&) = delete;
    Graph& operator=(Graph&&) = delete;

    // ========================================================================
    // Node Creation
    // ========================================================================

    /**
     * Create an input node (entry point)
     */
    Node* input(const std::string& name);

    /**
     * Create an output node (exit point)
     */
    Node* output(const std::string& name);

    /**
     * Create a custom node (must be subclass of Node)
     *
     * Template method allowing any Node subclass.
     */
    template<typename T, typename... Args>
    Node* node(const std::string& name, Args&&... args) {
        auto unique_ptr = std::make_unique<T>(name, std::forward<Args>(args)...);
        Node* ptr = unique_ptr.get();
        nodes_.push_back(std::move(unique_ptr));
        return ptr;
    }

    // ========================================================================
    // Graph Construction
    // ========================================================================

    /**
     * Create an edge from 'from' node to 'to' node
     *
     * @throws std::invalid_argument if nodes are invalid
     */
    void connect(Node* from, Node* to);

    // ========================================================================
    // Graph Introspection
    // ========================================================================

    /**
     * Get all nodes in the graph
     */
    const std::vector<std::unique_ptr<Node>>& nodes() const { return nodes_; }

    /**
     * Get all edges in the graph
     */
    const std::vector<Edge>& edges() const { return edges_; }

    /**
     * Get number of nodes
     */
    size_t node_count() const { return nodes_.size(); }

    /**
     * Get number of edges
     */
    size_t edge_count() const { return edges_.size(); }

    /**
     * Check if graph has been compiled
     */
    bool is_compiled() const { return compiled_; }

    /**
     * Get a mutable reference to the execution plan (after compilation)
     */
    const ExecutionPlan* get_plan() const { return plan_.get(); }

    // ========================================================================
    // Compilation Pipeline
    // ========================================================================

    /**
     * Validate, optimize, and compile the graph
     *
     * @returns Reference to ExecutionPlan
     * @throws std::runtime_error if validation fails
     */
    const ExecutionPlan& compile();

    /**
     * Get debug information about the graph
     */
    std::string debug_info() const;

private:
    std::vector<std::unique_ptr<Node>> nodes_;
    std::vector<Edge> edges_;
    std::unique_ptr<ExecutionPlan> plan_;
    bool compiled_ = false;
};

} // namespace forge
