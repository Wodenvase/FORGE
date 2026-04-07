#pragma once

/**
 * FORGE: Fast Orchestration & Runtime Graph Engine
 *
 * High-performance C++ library for building, optimizing, and executing
 * AI pipelines as computation graphs with zero Python bottlenecks.
 *
 * Usage:
 *   #include <forge.h>
 *
 *   forge::Graph g;
 *   auto input = g.input("query");
 *   auto processor = g.node<MyProcessor>("process");
 *   auto output = g.output("result");
 *
 *   g.connect(input, processor);
 *   g.connect(processor, output);
 *
 *   const auto& plan = g.compile();
 */

// ============================================================================
// Core Components
// ============================================================================

#include "src/core/types.h"
#include "src/core/tensor.h"
#include "src/core/node.h"
#include "src/core/graph.h"
#include "src/compiler/execution_plan.h"
#include "src/utils/logging.h"

// ============================================================================
// Namespace
// ============================================================================

namespace forge {

// Re-export key types at top level for convenience
using Graph = forge::Graph;
using Node = forge::Node;
using Tensor = forge::Tensor;
using ExecutionPlan = forge::ExecutionPlan;
using DataType = forge::DataType;
using NodeType = forge::NodeType;

} // namespace forge

#endif // FORGE_H
