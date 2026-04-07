#pragma once

#include "../core/node.h"
#include <vector>

namespace forge {

class Graph;
class ExecutionPlan;

/**
 * Graph scheduling functions
 *
 * Converts a validated DAG into an execution plan:
 *  - Topologically sorts nodes
 *  - Groups nodes into stages (for parallelization)
 *  - Generates execution plan
 */

/**
 * Generate an execution plan from the graph
 *
 * Performs topological sort and groups nodes into execution stages.
 *
 * @param graph The validated graph
 * @param plan Output execution plan (modified in-place)
 */
void generate_execution_plan(const Graph& graph, ExecutionPlan& plan);

/**
 * Perform topological sort on the graph
 *
 * @param graph The graph to sort
 * @return Vector of nodes in topological order
 */
std::vector<Node*> topological_sort(const Graph& graph);

} // namespace forge
