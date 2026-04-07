#pragma once

#include "executor.h"
#include <thread>
#include <vector>
#include <memory>

namespace forge {

/**
 * ParallelExecutor: Executes graphs with OpenMP parallelization
 */
class ParallelExecutor : public Executor {
public:
    /**
     * Create parallel executor for a compiled graph
     */
    explicit ParallelExecutor(const Graph& graph, int num_threads = 0);

    /**
     * Set number of OpenMP threads
     */
    void set_num_threads(int num_threads);

    /**
     * Run graph with parallelization
     */
    Tensor run_parallel(const std::string& input_name, void* data, size_t size);

    /**
     * Run graph with named inputs (parallel version)
     */
    Tensor run_parallel(const std::vector<std::pair<std::string, Tensor>>& inputs);

    /**
     * Get performance statistics
     */
    struct PerfStats {
        int num_threads_used;
        long long execution_time_ms;
        double speedup_vs_serial;
    };

    PerfStats get_perf_stats() const { return perf_stats_; }

private:
    int num_threads_;
    PerfStats perf_stats_;

    /**
     * Execute a single stage in parallel
     */
    void execute_stage_parallel(const ExecutionPlan::Stage* stage);
};

} // namespace forge
