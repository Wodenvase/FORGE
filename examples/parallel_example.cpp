#include <forge.h>
#include <iostream>
#include <iomanip>
#include <cstring>
#include <chrono>

using namespace forge;

int main() {
    std::cout << "╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║     FORGE - Parallel Execution Preview (Phase 3)     ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

    try {
        std::cout << "[*] Building multi-path financial analysis pipeline...\n";
        std::cout << "    This pipeline has parallel data retrieval paths\n\n";

        Graph g;

        // Query input
        auto* query = g.input("market_question");

        // Parallel retrievers
        auto* equity_retriever = g.node<RetrieverNode>("equity_data");
        auto* macro_retriever = g.node<RetrieverNode>("macro_data");

        // Merge node
        auto* data_merger = g.node<FormatterNode>("data_merger");

        // Analysis
        auto* analyzer = g.node<LLMNode>("market_analyzer");

        // Output
        auto* output = g.output("analysis_result");

        // Connect: Query → [Equity || Macro] → Merge → Analyze → Output
        g.connect(query, equity_retriever);
        g.connect(query, macro_retriever);

        g.connect(equity_retriever, data_merger);
        g.connect(macro_retriever, data_merger);

        g.connect(query, analyzer);          // Query also to analyzer
        g.connect(data_merger, analyzer);    // Merged data to analyzer

        g.connect(analyzer, output);

        std::cout << "[✓] Pipeline architecture:\n";
        std::cout << "    Query\n";
        std::cout << "      ├─→ Equity Retriever ─┐\n";
        std::cout << "      │                      ├─→ Merger → Analyzer → Output\n";
        std::cout << "      └─→ Macro Retriever  ─┘\n\n";

        // Compile
        std::cout << "[*] Compiling & analyzing parallelization opportunities...\n";
        const auto& plan = g.compile();

        std::cout << "[✓] Compilation complete\n";
        std::cout << "    Total nodes: " << g.node_count() << "\n";
        std::cout << "    Total edges: " << g.edge_count() << "\n";
        std::cout << "    Execution stages: " << plan.stage_count() << "\n\n";

        std::cout << "╔ Parallelization Opportunities ════════════════════════╗\n";
        for (size_t i = 0; i < plan.stages().size(); ++i) {
            const auto& stage = plan.stages()[i];
            std::cout << "║ Stage " << i << ": " << stage->nodes.size();
            if (stage->nodes.size() > 1) {
                std::cout << " nodes (PARALLELIZABLE!)";
            } else {
                std::cout << " node";
            }
            std::cout << std::string(23 - std::to_string(i).length() - std::to_string(stage->nodes.size()).length(), ' ') << "║\n";

            for (const auto* node : stage->nodes) {
                std::cout << "║   • " << node->name() << std::string(49 - node->name().length(), ' ') << "║\n";
            }
        }
        std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

        // Execute (linear for now, but structure ready for parallelization)
        std::cout << "[*] Executing pipeline (serial mode, Phase 3 will parallelize)...\n";

        auto start = std::chrono::high_resolution_clock::now();

        Executor executor(g);

        const char* input_query = "What's the market outlook given current macro conditions?";
        Tensor result = executor.run("market_question",
                                     (void*)const_cast<char*>(input_query),
                                     strlen(input_query) + 1);

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << "[✓] Execution complete\n\n";

        std::cout << "╔ Performance ══════════════════════════════════════════╗\n";
        std::cout << "║ Execution time: " << std::setw(35) << duration.count() << " ms ║\n";
        std::cout << "║ Phase 3 (Parallel) estimate: " << std::setw(21) << (duration.count() / 2) << " ms ║\n";
        std::cout << "║ Expected speedup: ~2x                                 ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

        std::cout << "[→] Phase 3 Implementation:\n";
        std::cout << "    - OpenMP task parallelism for independent retrievers\n";
        std::cout << "    - Thread pool for stage-level parallelization\n";
        std::cout << "    - Lock-free tensor passing\n";
        std::cout << "    - SIMD optimizations for data flow\n\n";

        std::cout << "[✓] Parallel execution preview completed!\n";

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "[✗] Error: " << e.what() << "\n";
        return 1;
    }
}
