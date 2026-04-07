#include <forge.h>
#include <iostream>
#include <iomanip>
#include <cstdio>

using namespace forge;

/**
 * Simple DAG Example: 3-node linear pipeline
 *
 * Demonstrates:
 *  - Creating nodes
 *  - Connecting them
 *  - Compiling the graph
 *  - Inspecting the execution plan
 */

class ProcessingNode : public Node {
public:
    ProcessingNode(const std::string& name)
        : Node(name, NodeType::CUSTOM) {}

    std::vector<std::string> get_input_names() const override {
        return {"input"};
    }

    std::string describe() const override {
        return "Generic processing node";
    }
};

int main() {
    printf("╔══════════════════════════════════════════════════╗\n");
    printf("║               FORGE - Simple DAG Example         ║\n");
    printf("╚══════════════════════════════════════════════════╝\n\n");

    try {
        // Create graph
        printf("[*] Creating graph...\n");
        Graph g;

        // Add nodes
        printf("[*] Adding nodes...\n");
        auto* input = g.input("data_input");
        auto* processor1 = g.node<ProcessingNode>("transform_1");
        auto* processor2 = g.node<ProcessingNode>("transform_2");
        auto* output = g.output("final_result");

        printf("    - Input node: %s\n", input->name().c_str());
        printf("    - Processor 1: %s\n", processor1->name().c_str());
        printf("    - Processor 2: %s\n", processor2->name().c_str());
        printf("    - Output node: %s\n\n", output->name().c_str());

        // Connect nodes
        printf("[*] Connecting nodes...\n");
        g.connect(input, processor1);
        g.connect(processor1, processor2);
        g.connect(processor2, output);

        printf("    ✓ input → processor1 → processor2 → output\n\n");

        // Compile graph
        printf("[*] Compiling graph...\n");
        const auto& plan = g.compile();

        printf("[✓] Graph compiled successfully!\n\n");

        // Print statistics
        printf("╔ Graph Statistics ════════════════════════════╗\n");
        printf("║  Nodes: %-40d ║\n", (int)g.node_count());
        printf("║  Edges: %-40d ║\n", (int)g.edge_count());
        printf("║  Compilation Status: Compiled              ║\n");
        printf("╚═══════════════════════════════════════════════╝\n\n");

        // Print execution plan
        printf("╔ Execution Plan ══════════════════════════════╗\n");
        printf("║  Execution Stages: %-30d ║\n", (int)plan.stage_count());
        printf("║  Total Nodes in Plan: %-27d ║\n", (int)plan.total_node_count());
        printf("╚═══════════════════════════════════════════════╝\n\n");

        // Print detailed plan
        printf("Execution Stages Details:\n");
        for (size_t i = 0; i < plan.stages().size(); ++i) {
            const auto& stage = plan.stages()[i];
            printf("  Stage %zu: %zu node(s)\n", i, stage->nodes.size());
            for (const auto* node : stage->nodes) {
                printf("    - [%s] %s: %s\n",
                          node_type_to_string(node->type()).c_str(),
                          node->name().c_str(),
                          node->describe().c_str()
                         );
            }
        }

        printf("\n[✓] Simple DAG example completed successfully!\n");
        printf("[*] Next: Run execution engine (Phase 2) to process data through this graph\n");

        return 0;

    } catch (const std::exception& e) {
        fprintf(stderr, "[✗] Error: %s\n", e.what());
        return 1;
    }
}
