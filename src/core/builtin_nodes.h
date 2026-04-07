#pragma once

#include "node.h"
#include "tensor.h"
#include <string>
#include <vector>

namespace forge {

/**
 * StringInput: Accepts string input
 */
class StringInputNode : public Node {
public:
    StringInputNode(const std::string& name) : Node(name, NodeType::INPUT) {}

    std::vector<std::string> get_input_names() const override { return {}; }
    std::string describe() const override { return "String input node"; }
    size_t output_arity() const override { return 1; }

    Tensor forward(const std::vector<Tensor*>& inputs) override {
        // Input node doesn't process, just passes data
        if (inputs.empty()) return Tensor();
        return inputs[0]->clone();
    }
};

/**
 * EmbeddingNode: Simulates text to embedding conversion
 */
class EmbeddingNode : public Node {
public:
    EmbeddingNode(const std::string& name, size_t embedding_dim = 384)
        : Node(name, NodeType::CUSTOM), embedding_dim_(embedding_dim) {}

    std::vector<std::string> get_input_names() const override { return {"text"}; }
    std::string describe() const override { return "Text embedding node"; }
    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }
    DataType output_type() const override { return DataType::BINARY; }

    Tensor forward(const std::vector<Tensor*>& inputs) override;

private:
    size_t embedding_dim_;
};

/**
 * RetrieverNode: Simulates document retrieval
 */
class RetrieverNode : public Node {
public:
    RetrieverNode(const std::string& name) : Node(name, NodeType::RETRIEVER) {}

    std::vector<std::string> get_input_names() const override { return {"query"}; }
    std::string describe() const override { return "Document retriever node"; }
    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }

    Tensor forward(const std::vector<Tensor*>& inputs) override;
};

/**
 * LLMNode: Simulates LLM inference
 */
class LLMNode : public Node {
public:
    LLMNode(const std::string& name) : Node(name, NodeType::LLM) {}

    std::vector<std::string> get_input_names() const override {
        return {"query", "documents"};
    }
    std::string describe() const override { return "LLM inference node"; }
    size_t input_arity() const override { return 2; }
    size_t output_arity() const override { return 1; }

    Tensor forward(const std::vector<Tensor*>& inputs) override;
};

/**
 * FormatterNode: Formats output
 */
class FormatterNode : public Node {
public:
    FormatterNode(const std::string& name) : Node(name, NodeType::FORMATTER) {}

    std::vector<std::string> get_input_names() const override { return {"data"}; }
    std::string describe() const override { return "Output formatter node"; }
    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }

    Tensor forward(const std::vector<Tensor*>& inputs) override {
        if (inputs.empty()) return Tensor();
        return inputs[0]->clone();
    }
};

} // namespace forge
