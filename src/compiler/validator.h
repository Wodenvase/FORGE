#pragma once

#include <string>

namespace forge {

class Graph;

/**
 * Graph validation functions
 *
 * Ensures:
 *  - DAG is acyclic (no cycles)
 *  - All inputs connected to at least one node
 *  - No orphaned nodes
 *  - Node validation passes
 */

/**
 * Validate the structure and connectivity of a graph
 *
 * @param graph The graph to validate
 * @throws std::runtime_error if validation fails
 */
void validate_graph(const Graph& graph);

/**
 * Check if the graph contains any cycles (must be DAG)
 *
 * @param graph The graph to check
 * @throws std::runtime_error if a cycle is found
 */
void check_acyclic(const Graph& graph);

/**
 * Check if all inputs are properly connected
 *
 * @param graph The graph to check
 * @throws std::runtime_error if disconnected input nodes found
 */
void check_connected_inputs(const Graph& graph);

/**
 * Check for orphaned nodes (no path from input to output)
 *
 * @param graph The graph to check
 * @throws std::runtime_error if orphaned nodes found
 */
void check_no_orphans(const Graph& graph);

} // namespace forge
