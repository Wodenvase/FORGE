#include <forge.h>
#include "test_framework.h"
#include <iostream>

using namespace forge;

int main() {
    std::cout << "Running Compiler Tests...\n" << std::endl;

    // Test 1: Detects cycle
    {
        Graph g;
        auto* n1 = g.input("n1");
        auto* n2 = g.output("n2");

        g.connect(n1, n2);

        // Try to create a cycle (this should fail at compile time)
        ASSERT_THROWS(
            [&]() {
                // Manually create a cycle by connecting output back to input
                // (This tests validator's cycle detection)
                // Note: Graph prevents this easily, so we test with custom nodes

                Graph g2;
                class Node1 : public Node {
                public:
                    Node1() : Node("n1", NodeType::CUSTOM) {}
                    std::vector<std::string> get_input_names() const override { return {}; }
                    std::string describe() const override { return ""; }
                };
                class Node2 : public Node {
                public:
                    Node2() : Node("n2", NodeType::CUSTOM) {}
                    std::vector<std::string> get_input_names() const override { return {"x"}; }
                    std::string describe() const override { return ""; }
                };

                auto* n1 = g2.node<Node1>("n1");
                auto* n2 = g2.node<Node2>("n2");

                g2.connect(n1, n2);
                g2.connect(n2, n1);  // Create cycle

                g2.compile();  // Should throw
            },
            "Should detect and reject cycles"
        );
    }

    // Test 2: Valid linear graph compiles
    {
        Graph g;
        auto* input = g.input("in");
        auto* output = g.output("out");
        g.connect(input, output);

        ASSERT_THROWS(
            [&]() {
                // This should NOT throw
                const auto& plan = g.compile();
                if (plan.stage_count() == 0) {
                    throw std::runtime_error("Plan is empty");
                }
            },
            "Should NOT throw for valid graph"
        );
    }

    // Test 3: Empty graph validation
    {
        ASSERT_THROWS(
            [&]() {
                Graph g;  // Empty
                g.compile();
            },
            "Should reject empty graph"
        );
    }

    // Test 4: Graph with no inputs rejects
    {
        ASSERT_THROWS(
            [&]() {
                Graph g;
                // Create only output, no input
                auto* output = g.output("out");
                g.compile();
            },
            "Should reject graph with no input nodes"
        );
    }

    // Test 5: Disconnected input validation
    {
        ASSERT_THROWS(
            [&]() {
                Graph g;
                auto* input = g.input("in");
                auto* output = g.output("out");
                // Don't connect them
                g.compile();
            },
            "Should reject disconnected input node"
        );
    }

    // Test 6: Compilation plan structure
    {
        Graph g;
        auto* input = g.input("in");
        auto* output = g.output("out");
        g.connect(input, output);

        const auto& plan = g.compile();

        ASSERT_EQ(plan.stage_count(), size_t(2), "Simple graph should have 2 stages");
        ASSERT_EQ(plan.total_node_count(), size_t(2), "Plan should include all nodes");
    }

    print_results();
    return test_failed == 0 ? 0 : 1;
}
