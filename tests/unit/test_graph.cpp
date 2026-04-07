#include <forge.h>
#include "test_framework.h"
#include <iostream>
#include <functional>

using namespace forge;

int main() {
    std::cout << "Running Graph Tests...\n" << std::endl;

    // Test 1: Create empty graph and add nodes
    {
        Graph g;
        auto* input = g.input("test_input");
        auto* output = g.output("test_output");

        ASSERT_EQ(g.node_count(), size_t(2), "Graph should have 2 nodes");
        ASSERT_TRUE(input != nullptr, "Input node should not be null");
        ASSERT_TRUE(output != nullptr, "Output node should not be null");
    }

    // Test 2: Connect nodes
    {
        Graph g;
        auto* input = g.input("input");
        auto* output = g.output("output");

        g.connect(input, output);

        ASSERT_EQ(g.edge_count(), size_t(1), "Graph should have 1 edge");
        ASSERT_EQ(input->outputs().size(), size_t(1), "Input should have 1 output");
        ASSERT_EQ(output->inputs().size(), size_t(1), "Output should have 1 input");
    }

    // Test 3: Prevent duplicate edges
    {
        Graph g;
        auto* input = g.input("input");
        auto* output = g.output("output");

        g.connect(input, output);
        g.connect(input, output);  // Duplicate

        ASSERT_EQ(g.edge_count(), size_t(1), "Duplicate edges should be prevented");
    }

    // Test 4: Reject null node connection
    {
        Graph g;
        auto* input = g.input("input");

        ASSERT_THROWS(
            [&]() { g.connect(input, nullptr); },
            "Should throw on null 'to' node"
        );
    }

    // Test 5: Simple compilation
    {
        Graph g;
        auto* input = g.input("input");
        auto* output = g.output("output");
        g.connect(input, output);

        const auto& plan = g.compile();

        ASSERT_TRUE(g.is_compiled(), "Graph should be compiled");
        ASSERT_EQ(plan.stage_count(), size_t(2), "Should have 2 stages (input, output)");
    }

    // Test 6: Complex graph compilation
    {
        Graph g;
        auto* input = g.input("input");

        // Simulate custom nodes
        class DummyNode : public Node {
        public:
            DummyNode(const std::string& name) : Node(name, NodeType::CUSTOM) {}
            std::vector<std::string> get_input_names() const override { return {"data"}; }
            std::string describe() const override { return "Dummy processing node"; }
        };

        auto* node1 = g.node<DummyNode>("processor1");
        auto* node2 = g.node<DummyNode>("processor2");
        auto* output = g.output("output");

        g.connect(input, node1);
        g.connect(node1, node2);
        g.connect(node2, output);

        const auto& plan = g.compile();

        ASSERT_EQ(g.node_count(), size_t(5), "Graph should have 5 nodes");
        ASSERT_EQ(g.edge_count(), size_t(4), "Graph should have 4 edges");
        ASSERT_EQ(plan.stage_count(), size_t(4), "Should have 4 sequential stages");
    }

    // Test 7: Reject null connections
    {
        Graph g;
        auto* input = g.input("input");

        ASSERT_THROWS(
            [&]() { g.connect(nullptr, input); },
            "Should throw on null 'from' node"
        );
    }

    // Test 8: Graph debug info
    {
        Graph g;
        auto* input = g.input("input");
        auto* output = g.output("output");
        g.connect(input, output);

        std::string debug = g.debug_info();
        ASSERT_TRUE(debug.find("nodes=2") != std::string::npos, "Debug info should contain node count");
    }

    print_results();
    return test_failed == 0 ? 0 : 1;
}
