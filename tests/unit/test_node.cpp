#include <forge.h>
#include "test_framework.h"
#include <iostream>

using namespace forge;

int main() {
    std::cout << "Running Node Tests...\n" << std::endl;

    // Test 1: Input node creation
    {
        InputNode node("test_input");
        ASSERT_EQ(node.type(), NodeType::INPUT, "Input node should have INPUT type");
        ASSERT_EQ(node.name(), std::string("test_input"), "Node name should match");
        ASSERT_TRUE(node.id() > 0, "Node should have valid ID");
    }

    // Test 2: Output node creation
    {
        OutputNode node("test_output");
        ASSERT_EQ(node.type(), NodeType::OUTPUT, "Output node should have OUTPUT type");
        ASSERT_TRUE(node.outputs().empty(), "Output node should have no outputs");
    }

    // Test 3: Node connections
    {
        InputNode in("input");
        OutputNode out("output");

        in.add_output(&out);
        out.add_input(&in);

        ASSERT_EQ(in.outputs().size(), size_t(1), "Input should have 1 output connection");
        ASSERT_EQ(out.inputs().size(), size_t(1), "Output should have 1 input connection");
    }

    // Test 4: Unique node IDs
    {
        InputNode n1("node1");
        InputNode n2("node2");
        InputNode n3("node3");

        ASSERT_TRUE(n1.id() != n2.id(), "Different nodes should have different IDs");
        ASSERT_TRUE(n2.id() != n3.id(), "Different nodes should have different IDs");
        ASSERT_TRUE(n1.id() < n2.id(), "IDs should be increasing");
    }

    // Test 5: Node debug info
    {
        InputNode node("test");
        std::string debug = node.debug_info();
        ASSERT_TRUE(debug.find("test") != std::string::npos, "Debug info should contain node name");
        ASSERT_TRUE(debug.find("INPUT") != std::string::npos, "Debug info should contain node type");
    }

    // Test 6: Custom node creation
    {
        class CustomProcessor : public Node {
        public:
            CustomProcessor(const std::string& name) : Node(name, NodeType::CUSTOM) {}
            std::vector<std::string> get_input_names() const override {
                return {"data", "context"};
            }
            std::string describe() const override {
                return "Processes data with context";
            }
            size_t input_arity() const override { return 2; }
            size_t output_arity() const override { return 1; }
        };

        CustomProcessor node("custom");
        ASSERT_EQ(node.type(), NodeType::CUSTOM, "Custom node should have CUSTOM type");
        ASSERT_EQ(node.input_arity(), size_t(2), "Should have 2 inputs");
        ASSERT_EQ(node.output_arity(), size_t(1), "Should have 1 output");

        auto inputs = node.get_input_names();
        ASSERT_EQ(inputs.size(), size_t(2), "Should have 2 input names");
    }

    print_results();
    return test_failed == 0 ? 0 : 1;
}
