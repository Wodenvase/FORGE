#include "parallel_executor.h"
#include <stdexcept>
#include <chrono>
#include <iostream>

#ifdef _OPENMP
#include <omp.h>
#endif

namespace forge {

ParallelExecutor::ParallelExecutor(const Graph& graph, int num_threads)
    : Executor(graph), num_threads_(num_threads) {
    if (num_threads_ <= 0) {
        #ifdef _OPENMP
        num_threads_ = omp_get_max_threads();
        #else
        num_threads_ = 1;
        #endif
    }

    perf_stats_ = {num_threads_, 0, 1.0};
}

void ParallelExecutor::set_num_threads(int num_threads) {
    if (num_threads > 0) {
        num_threads_ = num_threads;
        #ifdef _OPENMP
        omp_set_num_threads(num_threads);
        #endif
    }
}

void ParallelExecutor::execute_stage_parallel(const ExecutionPlan::Stage* stage) {
    if (!stage || stage->nodes.empty()) {
        return;
    }

    #ifdef _OPENMP
    #pragma omp parallel for num_threads(num_threads_)
    #endif
    for (size_t i = 0; i < stage->nodes.size(); ++i) {
        Node* node = stage->nodes[i];
        if (node->type() != NodeType::INPUT) {
            auto inputs = std::vector<Node*>(node->inputs().begin(), node->inputs().end());

            // Get input tensors
            std::vector<Tensor*> input_tensors;
            for (Node* input_node : inputs) {
                Tensor* tensor = context_.get_tensor(input_node);
                if (tensor) {
                    input_tensors.push_back(tensor);
                }
            }

            // Execute node
            try {
                Tensor result = node->forward(input_tensors);
                context_.set_tensor(node, std::move(result));
            } catch (const std::exception& e) {
                #ifdef _OPENM
                #pragma omp critical
                #endif
                {
                    std::cerr << "Error in parallel execution of node " << node->name() << ": " << e.what() << "\n";
                }
            }
        }
    }
}

Tensor ParallelExecutor::run_parallel(const std::string& input_name, void* data, size_t size) {
    auto start = std::chrono::high_resolution_clock::now();

    context_.clear();

    // Find and set input node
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

    Tensor input_tensor(data, size, DataType::STRING);
    context_.set_tensor(input_node, std::move(input_tensor));

    // Execute stages in parallel
    const auto& plan = graph_.get_plan();
    for (const auto& stage : plan->stages()) {
        execute_stage_parallel(stage.get());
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

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    perf_stats_.execution_time_ms = duration.count();

    return result->clone();
}

Tensor ParallelExecutor::run_parallel(const std::vector<std::pair<std::string, Tensor>>& inputs) {
    auto start = std::chrono::high_resolution_clock::now();

    context_.clear();

    // Set input tensors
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

    // Execute stages in parallel
    const auto& plan = graph_.get_plan();
    for (const auto& stage : plan->stages()) {
        execute_stage_parallel(stage.get());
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

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    perf_stats_.execution_time_ms = duration.count();

    return result->clone();
}

} // namespace forge
