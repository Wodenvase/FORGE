#include "execution_plan.h"
#include <numeric>
#include <sstream>

namespace forge {

std::string ExecutionPlan::Stage::debug_info() const {
    std::ostringstream oss;
    oss << "Stage(nodes=" << nodes.size() << ", deps=" << dependencies.size() << ")";
    return oss.str();
}

size_t ExecutionPlan::total_node_count() const {
    size_t count = 0;
    for (const auto* stage : stages_) {
        count += stage->nodes.size();
    }
    return count;
}

void ExecutionPlan::add_stage(const std::vector<Node*>& nodes) {
    auto stage = std::make_unique<Stage>();
    stage->nodes = nodes;
    Stage* stage_ptr = stage.get();
    stage_storage_.push_back(std::move(stage));
    stages_.push_back(stage_ptr);
}

std::string ExecutionPlan::debug_info() const {
    std::ostringstream oss;
    oss << "ExecutionPlan(stages=" << stages_.size() << ", total_nodes=" << total_node_count() << ")\n";

    for (size_t i = 0; i < stages_.size(); ++i) {
        const auto& stage = stages_[i];
        oss << "  Stage " << i << ": " << stage->nodes.size() << " nodes\n";
        for (const auto* node : stage->nodes) {
            oss << "    - " << node->name() << "\n";
        }
    }

    return oss.str();
}

} // namespace forge
