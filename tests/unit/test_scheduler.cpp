#include <forge.h>
#include "test_framework.h"
#include <iostream>

using namespace forge;

int main() {
    std::cout << "Running Scheduler Tests...\n" << std::endl;

    // Test 1: Linear graph topological order
    {
        Graph g;
        auto* n1 = g.input("1");
        auto* n2 = g.node<InputNode>("2");  // Reuse InputNode as placeholder
        auto* n3 = g.node<InputNode>("3");
        auto* n4 = g.output("4");

        g.connect(n1, n2);
        g.connect(n2, n3);
        g.connect(n3, n4);

        const auto& plan = g.compile();

        ASSERT_EQ(plan.stage_count(), size_t(4), "Linear graph should have 4 stages");
    }

    // Test 2: Diamond graph compilation
    {
        Graph g;
        auto* input = g.input("input");

        class Processor : public Node {
        public:
            Processor(const std::string& name) : Node(name, NodeType::CUSTOM) {}
            std::vector<std::string> get_input_names() const override { return {"data"}; }
            std::string describe() const override { return "Process"; }
        };

        auto* left = g.node<Processor>("left");
        auto* right = g.node<Processor>("right");
        auto* merge = g.node<Processor>("merge");
        auto* output = g.output("output");

        g.connect(input, left);
        g.connect(input, right);
        g.connect(left, merge);
        g.connect(right, merge);
        g.connect(merge, output);

        const auto& plan = g.compile();

        // Diamond: input, [left+right], merge, output = 3-4 stages
        ASSERT_TRUE(plan.stage_count() >= size_t(3), "Diamond should have at least 3 stages");
    }

    // Test 3: Execution plan node coverage
    {
        Graph g;
        auto* a = g.input("a");
        auto* b = g.node<InputNode>("b");
        auto* c = g.node<InputNode>("c");
        auto* out = g.output("out");

        g.connect(a, b);
        g.connect(b, c);
        g.connect(c, out);

        const auto& plan = g.compile();

        ASSERT_EQ(plan.total_node_count(), size_t(4), "Plan should include all 4 nodes");
    }

    // Test 4: Execution plan is deterministic
    {
        Graph g1;
        auto* i1 = g1.input("in");
        auto* o1 = g1.output("out");
        g1.connect(i1, o1);

        Graph g2;
        auto* i2 = g2.input("in");
        auto* o2 = g2.output("out");
        g2.connect(i2, o2);

        const auto& plan1 = g1.compile();
        const auto& plan2 = g2.compile();

        ASSERT_EQ(plan1.stage_count(), plan2.stage_count(),
                  "Same graphs should produce same plan structure");
    }

    // Test 5: Plan debug info
    {
        Graph g;
        auto* input = g.input("input");
        auto* output = g.output("output");
        g.connect(input, output);

        const auto& plan = g.compile();
        std::string debug = plan.debug_info();

        ASSERT_TRUE(debug.find("ExecutionPlan") != std::string::npos,
                    "Debug info should contain plan identifier");
        ASSERT_TRUE(debug.find("stages=") != std::string::npos,
                    "Debug info should contain stage count");
    }

    print_results();
    return test_failed == 0 ? 0 : 1;
}
