#include "scheduler.h"
#include "../core/graph.h"
#include "execution_plan.h"
#include <unordered_map>
#include <unordered_set>
#include <queue>

namespace forge {

std::vector<Node*> topological_sort(const Graph& graph) {
    // Kahn's algorithm for topological sort
    std::unordered_map<Node*, size_t> in_degree;
    std::unordered_map<Node*, std::vector<Node*>> adj_list;

    // Initialize in-degree for all nodes
    for (const auto& node : graph.nodes()) {
        in_degree[node.get()] = 0;
    }

    // Build adjacency list and calculate in-degrees
    for (const auto& edge : graph.edges()) {
        adj_list[edge.from].push_back(edge.to);
        in_degree[edge.to]++;
    }

    // Find all nodes with in-degree 0
    std::queue<Node*> q;
    for (const auto& node : graph.nodes()) {
        if (in_degree[node.get()] == 0) {
            q.push(node.get());
        }
    }

    std::vector<Node*> sorted_nodes;

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();
        sorted_nodes.push_back(current);

        // For each neighbor
        for (Node* neighbor : adj_list[current]) {
            in_degree[neighbor]--;
            if (in_degree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    // If sorted list doesn't include all nodes, there's a cycle
    // (This shouldn't happen if validation passed)
    if (sorted_nodes.size() != graph.node_count()) {
        throw std::runtime_error("Cycle detected during topological sort");
    }

    return sorted_nodes;
}

void generate_execution_plan(const Graph& graph, ExecutionPlan& plan) {
    // Get topologically sorted nodes
    auto sorted = topological_sort(graph);

    // Group nodes into stages:
    // For Phase 1, we create one stage per node level (depth from input)
    std::unordered_map<Node*, size_t> node_level;

    for (Node* node : sorted) {
        size_t max_input_level = 0;

        // Find max level of inputs
        for (Node* input : node->inputs()) {
            if (node_level.find(input) != node_level.end()) {
                max_input_level = std::max(max_input_level, node_level[input]);
            }
        }

        // This node is at level = max_input_level + 1
        // (unless it has no inputs, then level 0)
        if (node->inputs().empty()) {
            node_level[node] = 0;
        } else {
            node_level[node] = max_input_level + 1;
        }
    }

    // Group nodes by level
    std::unordered_map<size_t, std::vector<Node*>> stages_by_level;
    for (Node* node : sorted) {
        stages_by_level[node_level[node]].push_back(node);
    }

    // Add stages in order
    size_t max_level = 0;
    for (const auto& [level, nodes] : stages_by_level) {
        max_level = std::max(max_level, level);
    }

    for (size_t level = 0; level <= max_level; ++level) {
        if (stages_by_level.find(level) != stages_by_level.end()) {
            plan.add_stage(stages_by_level[level]);
        }
    }
}

} // namespace forge
