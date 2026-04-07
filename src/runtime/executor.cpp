#include "executor.h"
#include "../compiler/validator.h"
#include <stdexcept>
#include <sstream>

namespace forge {

// ============================================================================
// ExecutionContext Implementation
// ============================================================================

void ExecutionContext::set_tensor(Node* node, Tensor&& tensor) {
    if (!node) return;
    tensors_[node] = std::make_unique<Tensor>(std::move(tensor));
}

Tensor* ExecutionContext::get_tensor(Node* node) {
    auto it = tensors_.find(node);
    if (it != tensors_.end()) {
        return it->second.get();
    }
    return nullptr;
}

void ExecutionContext::clear() {
    tensors_.clear();
}

// ============================================================================
// Executor Implementation
// ============================================================================

Executor::Executor(const Graph& graph) : graph_(graph) {
    if (!graph_.is_compiled()) {
        throw std::runtime_error("Cannot execute uncompiled graph");
    }
}

std::vector<Tensor*> Executor::get_node_inputs(Node* node) {
    std::vector<Tensor*> inputs;
    for (Node* input_node : node->inputs()) {
        Tensor* tensor = context_.get_tensor(input_node);
        if (!tensor) {
            throw std::runtime_error(
                "Missing tensor for node: " + input_node->name()
            );
        }
        inputs.push_back(tensor);
    }
    return inputs;
}

void Executor::execute_node(Node* node) {
    // Input nodes don't need execution (data already set)
    if (node->type() == NodeType::INPUT) {
        return;
    }

    // Output nodes don't execute - they just pass through
    if (node->type() == NodeType::OUTPUT) {
        if (!node->inputs().empty()) {
            Tensor* input = context_.get_tensor(node->inputs()[0]);
            if (input) {
                context_.set_tensor(node, input->clone());
            }
        }
        return;
    }

    // Get input tensors
    auto inputs = get_node_inputs(node);

    // Execute node (virtual method)
    // Placeholder: real execution will call node.forward()
    // For now, we'll just pass through the first input
    if (!inputs.empty()) {
        Tensor result = inputs[0]->clone();
        context_.set_tensor(node, std::move(result));
    }
}

Tensor Executor::run(const std::string& input_name, void* data, size_t size) {
    context_.clear();

    // Find input node
    Node* input_node = nullptr;
    for (const auto& node : graph_.nodes()) {
        if (node->type() == NodeType::INPUT && node->name() == input_name) {
            input_node = node.get();
            break;
        }
    }

    if (!input_node) {
        throw std::runtime_error("Input node not found: " + input_name);
    }

    // Set input tensor
    Tensor input_tensor(data, size, DataType::STRING);
    context_.set_tensor(input_node, std::move(input_tensor));

    // Execute plan stages
    const auto& plan = graph_.get_plan();
    for (const auto& stage : plan->stages()) {
        for (Node* node : stage->nodes) {
            execute_node(node);
        }
    }

    // Get output
    Node* output_node = nullptr;
    for (const auto& node : graph_.nodes()) {
        if (node->type() == NodeType::OUTPUT) {
            output_node = node.get();
            break;
        }
    }

    if (!output_node) {
        throw std::runtime_error("Output node not found");
    }

    Tensor* result = context_.get_tensor(output_node);
    if (!result) {
        throw std::runtime_error("No output tensor produced");
    }

    return result->clone();
}

Tensor Executor::run(const std::vector<std::pair<std::string, Tensor>>& inputs) {
    context_.clear();

    // Set all input tensors
    for (const auto& [name, tensor] : inputs) {
        bool found = false;
        for (const auto& node : graph_.nodes()) {
            if (node->type() == NodeType::INPUT && node->name() == name) {
                context_.set_tensor(node.get(), tensor.clone());
                found = true;
                break;
            }
        }
        if (!found) {
            throw std::runtime_error("Input node not found: " + name);
        }
    }

    // Execute plan stages
    const auto& plan = graph_.get_plan();
    for (const auto& stage : plan->stages()) {
        for (Node* node : stage->nodes) {
            execute_node(node);
        }
    }

    // Get output
    Node* output_node = nullptr;
    for (const auto& node : graph_.nodes()) {
        if (node->type() == NodeType::OUTPUT) {
            output_node = node.get();
            break;
        }
    }

    if (!output_node) {
        throw std::runtime_error("Output node not found");
    }

    Tensor* result = context_.get_tensor(output_node);
    if (!result) {
        throw std::runtime_error("No output tensor produced");
    }

    return result->clone();
}

} // namespace forge
