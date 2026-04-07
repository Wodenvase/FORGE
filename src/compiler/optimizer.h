#pragma once

namespace forge {

class Graph;

/**
 * Graph optimization functions
 *
 * Phase 1: Minimal optimizations
 *  - Remove unreachable nodes (dead code elimination)
 *  - Basic connectivity analysis
 *
 * Phase 2+: Advanced optimizations
 *  - Operator fusion
 *  - Memory reuse analysis
 *  - Loop fusion
 */

/**
 * Optimize a graph structure
 *
 * @param graph The graph to optimize (may modify in-place)
 */
void optimize_graph(Graph& graph);

} // namespace forge
