#include <forge.h>
#include "test_framework.h"
#include <iostream>
#include <cstring>

using namespace forge;

int main() {
    std::cout << "Running Execution Tests...\n" << std::endl;

    // Test 1: Simple pass-through execution
    {
        Graph g;
        auto* input = g.input("data");
        auto* output = g.output("result");
        g.connect(input, output);

        const auto& plan = g.compile();
        Executor executor(g);

        const char* test_data = "Hello FORGE!";
        Tensor result = executor.run("data", (void*)const_cast<char*>(test_data), strlen(test_data) + 1);

        ASSERT_FALSE(result.is_empty(), "Execution should produce non-empty output");
        ASSERT_EQ(result.dtype(), DataType::STRING, "Output should be STRING type");
    }

    // Test 2: Built-in node execution (Embedding)
    {
        Graph g;
        auto* input = g.input("text");
        auto* embedder = g.node<EmbeddingNode>("embedder", 384);
        auto* output = g.output("embedding");

        g.connect(input, embedder);
        g.connect(embedder, output);

        const auto& plan = g.compile();
        Executor executor(g);

        const char* test_text = "Financial market analysis";
        Tensor result = executor.run("text", (void*)const_cast<char*>(test_text), strlen(test_text) + 1);

        ASSERT_FALSE(result.is_empty(), "Embedding should produce output");
        ASSERT_EQ(result.dtype(), DataType::BINARY, "Embedding should return BINARY (float array)");
    }

    // Test 3: Retriever node execution
    {
        Graph g;
        auto* query = g.input("query");
        auto* retriever = g.node<RetrieverNode>("retriever");
        auto* output = g.output("documents");

        g.connect(query, retriever);
        g.connect(retriever, output);

        const auto& plan = g.compile();
        Executor executor(g);

        const char* test_query = "market analysis";
        Tensor result = executor.run("query", (void*)const_cast<char*>(test_query), strlen(test_query) + 1);

        ASSERT_FALSE(result.is_empty(), "Retriever should return documents");
        ASSERT_EQ(result.dtype(), DataType::STRING, "Retrieved documents should be STRING");
    }

    // Test 4: Multi-stage pipeline (Query → Retriever → LLM → Output)
    {
        Graph g;
        auto* query_input = g.input("market_query");
        auto* retriever = g.node<RetrieverNode>("doc_retriever");
        auto* analyzer = g.node<LLMNode>("analyzer");
        auto* formatter = g.node<FormatterNode>("formatter");
        auto* output = g.output("analysis");

        g.connect(query_input, retriever);
        g.connect(query_input, analyzer);  // Query also goes to LLM
        g.connect(retriever, analyzer);    // Retrieved docs to LLM
        g.connect(analyzer, formatter);
        g.connect(formatter, output);

        const auto& plan = g.compile();
        ASSERT_EQ(plan.stage_count(), size_t(4), "Pipeline should have 4 stages");

        Executor executor(g);

        const char* test_query = "What is market outlook?";
        Tensor result = executor.run("market_query", (void*)const_cast<char*>(test_query), strlen(test_query) + 1);

        ASSERT_FALSE(result.is_empty(), "Analysis should produce output");
    }

    // Test 5: Execution context management
    {
        Graph g;
        auto* input = g.input("test");
        auto* output = g.output("result");
        g.connect(input, output);

        Executor executor(g);

        const char* data = "test data";
        executor.run("test", (void*)const_cast<char*>(data), strlen(data) + 1);

        const auto& context = executor.context();
        ASSERT_TRUE(&context != nullptr, "Execution context should be valid");
    }

    // Test 6: Memory management
    {
        MemoryManager mm(1024 * 10);  // 10KB

        Tensor t1 = mm.allocate_tensor(512, DataType::BINARY);
        ASSERT_EQ(t1.size(), size_t(512), "Allocated tensor should have correct size");

        auto stats = mm.get_stats();
        ASSERT_EQ(stats.total_allocated, size_t(512), "Memory stats should track allocation");
        ASSERT_TRUE(stats.utilization_percent > 0, "Utilization should be > 0");
    }

    // Test 7: LLM output contains expected keywords
    {
        Graph g;
        auto* query = g.input("q");
        auto* retriever = g.node<RetrieverNode>("ret");
        auto* llm = g.node<LLMNode>("llm");
        auto* output = g.output("out");

        g.connect(query, retriever);
        g.connect(query, llm);
        g.connect(retriever, llm);
        g.connect(llm, output);

        Executor executor(g);

        const char* q = "market";
        Tensor result = executor.run("q", (void*)const_cast<char*>(q), strlen(q) + 1);

        ASSERT_FALSE(result.is_empty(), "LLM should produce output");

        // Verify it's reasonable output
        const char* output_str = reinterpret_cast<const char*>(result.data());
        std::string output_text(output_str);

        ASSERT_TRUE(output_text.find("market") != std::string::npos ||
                    output_text.find("Recommend") != std::string::npos,
                    "LLM output should contain market or recommendation keywords");
    }

    print_results();
    return test_failed == 0 ? 0 : 1;
}
