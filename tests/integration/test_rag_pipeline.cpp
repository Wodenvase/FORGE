#include <forge.h>
#include "test_framework.h"
#include <iostream>

using namespace forge;

// Financial RAG pipeline components
class Retriever : public Node {
public:
    Retriever(const std::string& name) : Node(name, NodeType::RETRIEVER) {}

    std::vector<std::string> get_input_names() const override {
        return {"query"};
    }

    std::string describe() const override {
        return "Financial document retriever - retrieves market data and reports";
    }

    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }
};

class LLMNode : public Node {
public:
    LLMNode(const std::string& name) : Node(name, NodeType::LLM) {}

    std::vector<std::string> get_input_names() const override {
        return {"documents", "query"};
    }

    std::string describe() const override {
        return "LLM node - generates analysis from documents and query";
    }

    size_t input_arity() const override { return 2; }
    size_t output_arity() const override { return 1; }
};

class Formatter : public Node {
public:
    Formatter(const std::string& name) : Node(name, NodeType::FORMATTER) {}

    std::vector<std::string> get_input_names() const override {
        return {"response"};
    }

    std::string describe() const override {
        return "Formatter - structures LLM output into actionable insights";
    }

    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }
};

int main() {
    std::cout << "Running Financial RAG Integration Tests...\n" << std::endl;

    // Test: Build and compile financial RAG pipeline
    {
        Graph g;

        // Build pipeline: query → retriever → llm → formatter → answer
        auto* query_input = g.input("market_query");
        auto* retriever = g.node<Retriever>("market_retriever");
        auto* llm = g.node<LLMNode>("analysis_llm");
        auto* formatter = g.node<Formatter>("response_formatter");
        auto* answer_output = g.output("trading_signal");

        // Connect the pipeline
        g.connect(query_input, retriever);
        g.connect(retriever, llm);
        g.connect(llm, formatter);
        g.connect(formatter, answer_output);

        ASSERT_EQ(g.node_count(), size_t(5), "RAG pipeline should have 5 nodes");
        ASSERT_EQ(g.edge_count(), size_t(4), "RAG pipeline should have 4 edges");

        // Compile and verify
        const auto& plan = g.compile();

        ASSERT_TRUE(g.is_compiled(), "Graph should be compiled");
        ASSERT_EQ(plan.stage_count(), size_t(4), "RAG should have 4 sequential stages");
        ASSERT_EQ(plan.total_node_count(), size_t(5), "Plan should include all nodes");

        std::cout << "\nFinancial RAG Pipeline Debug Info:\n" << g.debug_info() << std::endl;
        std::cout << "\nExecution Plan:\n" << plan.debug_info() << std::endl;
    }

    // Test: Parallel retrieval paths (simplified)
    {
        Graph g;

        auto* input = g.input("query");
        auto* retriever1 = g.node<Retriever>("equity_retriever");
        auto* retriever2 = g.node<Retriever>("macro_retriever");
        auto* merger = g.node<Formatter>("data_merger");
        auto* llm = g.node<LLMNode>("analysis");
        auto* output = g.output("result");

        // Parallel retrieval
        g.connect(input, retriever1);
        g.connect(input, retriever2);
        g.connect(retriever1, merger);
        g.connect(retriever2, merger);
        g.connect(merger, llm);
        g.connect(llm, output);

        const auto& plan = g.compile();

        ASSERT_TRUE(plan.stage_count() <= size_t(5), "Parallel retrieval should be optimized");
        std::cout << "\nParallel RAG Plan:\n" << plan.debug_info() << std::endl;
    }

    // Test: Multi-stage financial analysis
    {
        Graph g;

        auto* query = g.input("market_question");
        auto* eq_data = g.node<Retriever>("equity_data_retriever");
        auto* rates_data = g.node<Retriever>("rates_data_retriever");
        auto* sentiment = g.node<Retriever>("sentiment_retriever");

        // Multiple analysis stages
        auto* primary_analysis = g.node<LLMNode>("primary_analysis");
        auto* secondary_analysis = g.node<LLMNode>("cross_check_analysis");

        auto* final_formatter = g.node<Formatter>("executive_summary");
        auto* result = g.output("investment_recommendation");

        // Build multi-stage pipeline
        g.connect(query, eq_data);
        g.connect(query, rates_data);
        g.connect(query, sentiment);

        g.connect(eq_data, primary_analysis);
        g.connect(rates_data, primary_analysis);
        g.connect(sentiment, secondary_analysis);

        g.connect(primary_analysis, secondary_analysis);
        g.connect(secondary_analysis, final_formatter);
        g.connect(final_formatter, result);

        const auto& plan = g.compile();

        ASSERT_EQ(g.node_count(), size_t(10), "Multi-stage should have 10 nodes");
        std::cout << "\nMulti-Stage Financial Analysis Plan:\n" << plan.debug_info() << std::endl;
    }

    print_results();
    return test_failed == 0 ? 0 : 1;
}
