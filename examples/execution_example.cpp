#include <forge.h>
#include <iostream>
#include <iomanip>
#include <cstring>

using namespace forge;

int main() {
    std::cout << "╔════════════════════════════════════════════════════════╗\n";
    std::cout << "║          FORGE - Execution Example (Phase 2)          ║\n";
    std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

    try {
        // Build and execute a simple pipeline
        std::cout << "[*] Building pipeline: Input → Retriever → Formatter → Output\n";

        Graph g;
        auto* query_input = g.input("market_query");
        auto* retriever = g.node<RetrieverNode>("document_retriever");
        auto* formatter = g.node<FormatterNode>("output_formatter");
        auto* output = g.output("retrieved_documents");

        g.connect(query_input, retriever);
        g.connect(retriever, formatter);
        g.connect(formatter, output);

        std::cout << "[✓] Pipeline built\n\n";

        // Compile
        std::cout << "[*] Compiling pipeline...\n";
        const auto& plan = g.compile();
        std::cout << "[✓] Pipeline compiled\n";
        std::cout << "    Execution stages: " << plan.stage_count() << "\n\n";

        // Create executor
        std::cout << "[*] Creating executor...\n";
        Executor executor(g);
        std::cout << "[✓] Executor created\n\n";

        // Run pipeline
        std::cout << "[*] Running pipeline with input query...\n";
        const char* input_query = "What is the current market sentiment?";
        std::cout << "    Query: \"" << input_query << "\"\n\n";

        Tensor result = executor.run("market_query",
                                     (void*)const_cast<char*>(input_query),
                                     strlen(input_query) + 1);

        std::cout << "[✓] Pipeline execution completed\n\n";

        // Display results
        std::cout << "╔ Execution Results ════════════════════════════════════╗\n";
        std::cout << "║ Output Tensor Info:                                  ║\n";
        std::cout << "║  Size: " << std::setw(45) << result.size() << " ║\n";
        std::cout << "║  Type: " << std::setw(45) << data_type_to_string(result.dtype()) << " ║\n";
        std::cout << "║  Empty: " << std::setw(44) << (result.is_empty() ? "No" : "Yes") << " ║\n";
        std::cout << "╚════════════════════════════════════════════════════════╝\n\n";

        // Show retrieved documents
        std::cout << "Retrieved Documents:\n";
        std::cout << "─────────────────────────────────────────────────────────\n";

        if (result.data()) {
            const char* doc_text = reinterpret_cast<const char*>(result.data());
            std::cout << doc_text << "\n";
        }

        std::cout << "─────────────────────────────────────────────────────────\n\n";

        std::cout << "[✓] Execution example completed successfully!\n";

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "[✗] Error: " << e.what() << "\n";
        return 1;
    }
}
