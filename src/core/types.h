#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace forge {

// ============================================================================
// Enumerations
// ============================================================================

/**
 * NodeType: Classification of node function in the pipeline
 */
enum class NodeType {
    INPUT,      // Entry point for data
    OUTPUT,     // Exit point for results
    RETRIEVER,  // Data retrieval node
    LLM,        // Language model node
    FORMATTER,  // Data formatting/transformation
    CUSTOM      // User-defined node type
};

/**
 * DataType: Type of data flowing through edges
 */
enum class DataType {
    UNKNOWN,    // Unknown/unspecified
    STRING,     // Text data
    FLOAT32,    // 32-bit floating point
    FLOAT64,    // 64-bit floating point
    INT32,      // 32-bit integer
    INT64,      // 64-bit integer
    BINARY,     // Binary data (tensors, etc)
    JSON        // JSON-formatted data
};

// ============================================================================
// Constants
// ============================================================================

static constexpr uint64_t INVALID_NODE_ID = 0;
static constexpr size_t MAX_GRAPH_NODES = 10000;
static constexpr size_t MAX_NODE_INPUTS = 100;
static constexpr size_t MAX_NODE_OUTPUTS = 100;

// ============================================================================
// Forward Declarations
// ============================================================================

class Node;
class Graph;
class Tensor;
class ExecutionPlan;

// ============================================================================
// Type Aliases
// ============================================================================

using NodeID = uint64_t;
using StageIndex = size_t;

// ============================================================================
// Helper Functions
// ============================================================================

/**
 * Convert DataType enum to string representation
 */
std::string data_type_to_string(DataType dtype);

/**
 * Convert NodeType enum to string representation
 */
std::string node_type_to_string(NodeType ntype);

/**
 * Convert string to DataType enum (throws on invalid input)
 */
DataType string_to_data_type(const std::string& s);

} // namespace forge
