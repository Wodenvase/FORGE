#pragma once

#include "../core/node.h"
#include <vector>

namespace forge {

/**
 * ExecutionPlan: Compiled DAG representation ready for execution
 *
 * Contains:
 *  - Topologically sorted execution stages
 *  - Dependency information
 *  - Ready for serial or parallel execution
 */
class ExecutionPlan {
public:
    /**
     * Stage: A group of nodes that can run independently
     */
    struct Stage {
        std::vector<Node*> nodes;           // Nodes in this stage
        std::vector<Stage*> dependencies;   // Stages this depends on

        std::string debug_info() const;
    };

    // ========================================================================
    // Constructors
    // ========================================================================

    ExecutionPlan() = default;
    ~ExecutionPlan() = default;

    // Non-copyable
    ExecutionPlan(const ExecutionPlan&) = delete;
    ExecutionPlan& operator=(const ExecutionPlan&) = delete;

    // ========================================================================
    // Access Methods
    // ========================================================================

    /**
     * Get execution stages in order
     */
    const std::vector<Stage*>& stages() const { return stages_; }

    /**
     * Get number of stages
     */
    size_t stage_count() const { return stages_.size(); }

    /**
     * Get total number of nodes across all stages
     */
    size_t total_node_count() const;

    /**
     * Get debug information
     */
    std::string debug_info() const;

    // ========================================================================
    // Internal Methods
    // ========================================================================

    /**
     * Add a stage (called by scheduler)
     */
    void add_stage(const std::vector<Node*>& nodes);

private:
    std::vector<std::unique_ptr<Stage>> stage_storage_;
    std::vector<Stage*> stages_;
};

} // namespace forge
