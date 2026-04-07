#include "graph.h"
#include "../compiler/execution_plan.h"
#include "../compiler/validator.h"
#include "../compiler/optimizer.h"
#include "../compiler/scheduler.h"
#include <sstream>
#include <stdexcept>

namespace forge {

Graph::Graph() = default;

Node* Graph::input(const std::string& name) {
    auto node_ptr = std::make_unique<InputNode>(name);
    Node* ptr = node_ptr.get();
    nodes_.push_back(std::move(node_ptr));
    return ptr;
}

Node* Graph::output(const std::string& name) {
    auto node_ptr = std::make_unique<OutputNode>(name);
    Node* ptr = node_ptr.get();
    nodes_.push_back(std::move(node_ptr));
    return ptr;
}

void Graph::connect(Node* from, Node* to) {
    if (from == nullptr || to == nullptr) {
        throw std::invalid_argument("Cannot connect null nodes");
    }

    // Check that both nodes are in the graph
    bool from_found = false, to_found = false;
    for (const auto& node : nodes_) {
        if (node.get() == from) from_found = true;
        if (node.get() == to) to_found = true;
    }

    if (!from_found || !to_found) {
        throw std::invalid_argument("Node not in graph");
    }

    // Add the edge
    edges_.push_back({from, to});

    // Update node connections
    from->add_output(to);
    to->add_input(from);
}

const ExecutionPlan& Graph::compile() {
    if (compiled_) {
        return *plan_;
    }

    // Step 1: Validate the graph
    validate_graph(*this);

    // Step 2: Optimize the graph (stub for Phase 1)
    optimize_graph(*this);

    // Step 3: Generate execution plan (topological sort)
    plan_ = std::make_unique<ExecutionPlan>();
    generate_execution_plan(*this, *plan_);

    compiled_ = true;
    return *plan_;
}

std::string Graph::debug_info() const {
    std::ostringstream oss;
    oss << "Graph(nodes=" << nodes_.size() << ", edges=" << edges_.size()
        << ", compiled=" << (compiled_ ? "true" : "false") << ")\n";

    for (const auto& node : nodes_) {
        oss << "  " << node->debug_info() << "\n";
    }

    return oss.str();
}

} // namespace forge
