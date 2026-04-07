#include "types.h"
#include <stdexcept>
#include <unordered_map>

namespace forge {

std::string data_type_to_string(DataType dtype) {
    switch(dtype) {
        case DataType::UNKNOWN: return "UNKNOWN";
        case DataType::STRING: return "STRING";
        case DataType::FLOAT32: return "FLOAT32";
        case DataType::FLOAT64: return "FLOAT64";
        case DataType::INT32: return "INT32";
        case DataType::INT64: return "INT64";
        case DataType::BINARY: return "BINARY";
        case DataType::JSON: return "JSON";
    }
    return "UNKNOWN";
}

std::string node_type_to_string(NodeType ntype) {
    switch(ntype) {
        case NodeType::INPUT: return "INPUT";
        case NodeType::OUTPUT: return "OUTPUT";
        case NodeType::RETRIEVER: return "RETRIEVER";
        case NodeType::LLM: return "LLM";
        case NodeType::FORMATTER: return "FORMATTER";
        case NodeType::CUSTOM: return "CUSTOM";
    }
    return "UNKNOWN";
}

DataType string_to_data_type(const std::string& s) {
    if (s == "STRING") return DataType::STRING;
    if (s == "FLOAT32") return DataType::FLOAT32;
    if (s == "FLOAT64") return DataType::FLOAT64;
    if (s == "INT32") return DataType::INT32;
    if (s == "INT64") return DataType::INT64;
    if (s == "BINARY") return DataType::BINARY;
    if (s == "JSON") return DataType::JSON;
    return DataType::UNKNOWN;
}

} // namespace forge
