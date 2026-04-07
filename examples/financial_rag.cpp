#include <forge.h>
#include <iostream>
#include <iomanip>
#include <cstdio>

using namespace forge;

/**
 * Financial RAG Pipeline Example
 *
 * A realistic financial analysis pipeline:
 *  Query → Retrieve Financial Data → LLM Analysis → Format Output
 *
 * Demonstrates:
 *  - Domain-specific node types
 *  - Complex graph topology
 *  - Real-world use case
 */

class FinancialRetriever : public Node {
public:
    FinancialRetriever(const std::string& name)
        : Node(name, NodeType::RETRIEVER) {}

    std::vector<std::string> get_input_names() const override {
        return {"query"};
    }

    std::string describe() const override {
        return "Financial data retriever (market data, earnings reports, news)";
    }

    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }
};

class FinancialLLM : public Node {
public:
    FinancialLLM(const std::string& name)
        : Node(name, NodeType::LLM) {}

    std::vector<std::string> get_input_names() const override {
        return {"documents", "query"};
    }

    std::string describe() const override {
        return "Financial analysis LLM (GPT-4 or similar)";
    }

    size_t input_arity() const override { return 2; }
    size_t output_arity() const override { return 1; }
};

class InsightFormatter : public Node {
public:
    InsightFormatter(const std::string& name)
        : Node(name, NodeType::FORMATTER) {}

    std::vector<std::string> get_input_names() const override {
        return {"analysis"};
    }

    std::string describe() const override {
        return "Formats insights into trading signals or investment recommendations";
    }

    size_t input_arity() const override { return 1; }
    size_t output_arity() const override { return 1; }
};

int main() {
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║        FORGE - Financial RAG Pipeline Example         ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n\n");

    try {
        // Create graph
        printf("[*] Building Financial RAG Pipeline...\n\n");
        Graph g;

        // Define pipeline stages
        printf("  Stage 1: Query Input\n");
        auto* market_query = g.input("market_question");
        printf("    └─ %s\n\n", market_query->name().c_str());

        printf("  Stage 2: Parallel Data Retrieval\n");
        auto* equity_retriever = g.node<FinancialRetriever>("equity_data_retriever");
        auto* macro_retriever = g.node<FinancialRetriever>("macro_retriever");
        auto* sentiment_retriever = g.node<FinancialRetriever>("news_sentiment_retriever");

        printf("    ├─ %s (Equity info: stocks, indices)\n", equity_retriever->name().c_str());
        printf("    ├─ %s (Macro data: rates, inflation, GDP)\n", macro_retriever->name().c_str());
        printf("    └─ %s (Sentiment: news, social media)\n\n", sentiment_retriever->name().c_str());

        printf("  Stage 3: Data Aggregation\n");
        auto* data_merger = g.node<InsightFormatter>("data_aggregator");
        printf("    └─ %s (Combines all retrieved data)\n\n", data_merger->name().c_str());

        printf("  Stage 4: Financial Analysis\n");
        auto* primary_analyst = g.node<FinancialLLM>("primary_analyst");
        printf("    └─ %s (Initial analysis)\n\n", primary_analyst->name().c_str());

        printf("  Stage 5: Risk Assessment\n");
        auto* risk_analyzer = g.node<FinancialLLM>("risk_analyzer");
        printf("    └─ %s (Evaluates risks)\n\n", risk_analyzer->name().c_str());

        printf("  Stage 6: Final Recommendations\n");
        auto* recommendation_formatter = g.node<InsightFormatter>("recommendation_engine");
        printf("    └─ %s (Generates trading signals)\n\n", recommendation_formatter->name().c_str());

        printf("  Stage 7: Output\n");
        auto* investment_signal = g.output("investment_signal");
        printf("    └─ %s\n\n", investment_signal->name().c_str());

        // Connect the pipeline
        printf("[*] Connecting pipeline...\n");

        // Query flows to retrievers
        g.connect(market_query, equity_retriever);
        g.connect(market_query, macro_retriever);
        g.connect(market_query, sentiment_retriever);

        // Retrievers converge at merger
        g.connect(equity_retriever, data_merger);
        g.connect(macro_retriever, data_merger);
        g.connect(sentiment_retriever, data_merger);

        // Primary analysis
        g.connect(market_query, primary_analyst);
        g.connect(data_merger, primary_analyst);

        // Risk analysis
        g.connect(primary_analyst, risk_analyzer);
        g.connect(data_merger, risk_analyzer);

        // Final recommendation
        g.connect(risk_analyzer, recommendation_formatter);
        g.connect(primary_analyst, recommendation_formatter);

        // Output
        g.connect(recommendation_formatter, investment_signal);

        printf("    ✓ Pipeline connected! (%zu edges)\n\n", g.edge_count());

        // Compile
        printf("[*] Compiling pipeline...\n");
        const auto& plan = g.compile();

        printf("[✓] Financial RAG pipeline compiled successfully!\n\n");

        // Statistics
        printf("╔ Pipeline Statistics ═════════════════════════════════╗\n");
        printf("║  Total Nodes: %-38zu ║\n", g.node_count());
        printf("║  Total Edges: %-38zu ║\n", g.edge_count());
        printf("║  Execution Stages: %-35zu ║\n", plan.stage_count());
        printf("║  Status: Ready for Execution (Phase 2)              ║\n");
        printf("╚═══════════════════════════════════════════════════════╝\n\n");

        // Execution plan details
        printf("Execution Plan Stages:\n");
        for (size_t i = 0; i < plan.stages().size(); ++i) {
            printf("  Stage %zu: %zu node(s)\n", i, plan.stages()[i]->nodes.size());
            for (const auto* node : plan.stages()[i]->nodes) {
                printf("    • [%s] %s\n",
                          node_type_to_string(node->type()).c_str(),
                          node->name().c_str()
                         );
            }
        }

        printf("\n╔ Configuration ════════════════════════════════════════╗\n");
        printf("║  Use Case: Financial Market Analysis & Trading Signals\n");
        printf("║  Latency Target: < 500ms end-to-end\n");
        printf("║  Parallelization: Data retrieval parallelizable\n");
        printf("║  Phase 2 Action: Implement LLM & Retrieval backends\n");
        printf("╚═══════════════════════════════════════════════════════╝\n\n");

        printf("[✓] Financial RAG pipeline structure validated!\n");
        printf("[→] Ready for Phase 2: Implement execution engine\n");

        return 0;

    } catch (const std::exception& e) {
        fprintf(stderr, "[✗] Error: %s\n", e.what());
        return 1;
    }
}
