#include "builtin_nodes.h"
#include <cstring>
#include <sstream>
#include <numeric>

namespace forge {

// ============================================================================
// EmbeddingNode
// ============================================================================

Tensor EmbeddingNode::forward(const std::vector<Tensor*>& inputs) {
    if (inputs.empty() || !inputs[0]) {
        return Tensor();
    }

    // Simulate embedding: create fixed-size float array
    size_t embedding_size = embedding_dim_ * sizeof(float);
    float* embedding = new float[embedding_dim_];

    // Simple deterministic embedding (real system would use neural network)
    for (size_t i = 0; i < embedding_dim_; ++i) {
        embedding[i] = static_cast<float>(i) / embedding_dim_;
    }

    return Tensor(embedding, embedding_size, DataType::BINARY);
}

// ============================================================================
// RetrieverNode
// ============================================================================

Tensor RetrieverNode::forward(const std::vector<Tensor*>& inputs) {
    if (inputs.empty() || !inputs[0]) {
        return Tensor();
    }

    // Simulate document retrieval: return mock documents
    std::string mock_docs =
        "Document 1: Financial markets show strong momentum.\n"
        "Document 2: Interest rates expected to remain stable.\n"
        "Document 3: Tech sector leads market gains today.";

    char* docs_data = new char[mock_docs.size() + 1];
    std::strcpy(docs_data, mock_docs.c_str());

    return Tensor(docs_data, mock_docs.size() + 1, DataType::STRING);
}

// ============================================================================
// LLMNode
// ============================================================================

Tensor LLMNode::forward(const std::vector<Tensor*>& inputs) {
    if (inputs.size() < 2) {
        return Tensor();
    }

    // Simulate LLM inference: combine query and documents
    std::ostringstream oss;
    oss << "Based on the provided documents, ";
    oss << "the current market shows positive momentum with tech leading gains. ";
    oss << "Interest rates remain stable, supporting continued investment. ";
    oss << "Recommendation: HOLD existing positions, consider limited new purchases.";

    std::string response = oss.str();
    char* response_data = new char[response.size() + 1];
    std::strcpy(response_data, response.c_str());

    return Tensor(response_data, response.size() + 1, DataType::STRING);
}

} // namespace forge
