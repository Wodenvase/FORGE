#include "validator.h"
#include "../core/graph.h"
#include "../core/node.h"
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <functional>
#include <stdexcept>
#include <sstream>

namespace forge {

void check_acyclic(const Graph& graph) {
    // Use DFS to detect cycles
    // Color: 0 = white, 1 = gray, 2 = black
    std::unordered_map<Node*, int> color;

    for (const auto& node : graph.nodes()) {
        color[node.get()] = 0;
    }

    auto has_cycle = false;
    std::string cycle_path;

    std::function<bool(Node*, std::string)> dfs = [&](Node* node, std::string path) -> bool {
        color[node] = 1;  // Mark as gray (visiting)
        path += " -> " + node->name();

        for (Node* neighbor : node->outputs()) {
            if (color[neighbor] == 1) {
                // Back edge found (cycle)
                cycle_path = path + " -> " + neighbor->name() + " (cycle!)";
                return true;
            }
            if (color[neighbor] == 0) {
                if (dfs(neighbor, path)) {
                    return true;
                }
            }
        }

        color[node] = 2;  // Mark as black (visited)
        return false;
    };

    // Check all unvisited nodes
    for (const auto& node : graph.nodes()) {
        if (color[node.get()] == 0) {
            if (dfs(node.get(), node->name())) {
                throw std::runtime_error("Cycle detected in graph: " + cycle_path);
            }
        }
    }
}

void check_connected_inputs(const Graph& graph) {
    // Find all input nodes
    std::vector<Node*> input_nodes;
    for (const auto& node : graph.nodes()) {
        if (node->type() == NodeType::INPUT) {
            input_nodes.push_back(node.get());
        }
    }

    if (input_nodes.empty()) {
        throw std::runtime_error("Graph has no input nodes");
    }

    // Check each input is connected to at least one other node
    for (Node* input : input_nodes) {
        if (input->outputs().empty()) {
            throw std::runtime_error("Input node '" + input->name() + "' has no outgoing connections");
        }
    }
}

void check_no_orphans(const Graph& graph) {
    // Find all input and output nodes
    std::unordered_set<Node*> special_nodes;
    std::vector<Node*> input_nodes;

    for (const auto& node : graph.nodes()) {
        if (node->type() == NodeType::INPUT || node->type() == NodeType::OUTPUT) {
            special_nodes.insert(node.get());
        }
        if (node->type() == NodeType::INPUT) {
            input_nodes.push_back(node.get());
        }
    }

    // BFS from all input nodes to find reachable nodes
    std::unordered_set<Node*> reachable;
    std::queue<Node*> q;

    for (Node* input : input_nodes) {
        q.push(input);
        reachable.insert(input);
    }

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        for (Node* neighbor : current->outputs()) {
            if (reachable.find(neighbor) == reachable.end()) {
                reachable.insert(neighbor);
                q.push(neighbor);
            }
        }
    }

    // Check all nodes are reachable
    for (const auto& node : graph.nodes()) {
        if (reachable.find(node.get()) == reachable.end()) {
            throw std::runtime_error("Node '" + node->name() + "' is unreachable from inputs (orphaned)");
        }
    }
}

void validate_graph(const Graph& graph) {
    if (graph.node_count() == 0) {
        throw std::runtime_error("Graph is empty");
    }

    // Run validation checks
    check_acyclic(graph);
    check_connected_inputs(graph);
    check_no_orphans(graph);

    // Call validate on each node
    for (const auto& node : graph.nodes()) {
        try {
            node->validate();
        } catch (const std::exception& e) {
            throw std::runtime_error("Node '" + node->name() + "' validation failed: " + e.what());
        }
    }
}

} // namespace forge
