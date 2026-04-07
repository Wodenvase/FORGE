#!/usr/bin/env python3
"""
FORGE Python Example - Financial RAG Pipeline

Demonstrates:
1. Building a computation graph in Python
2. Compiling for optimization
3. Executing with data flow
"""

import sys
sys.path.insert(0, '/Users/dipantabhattacharyya/FORGE/scripts')

import forge


def main():
    print("=" * 60)
    print("FORGE - Python API Example (Phase 5)")
    print("=" * 60)
    print()

    print("[*] Building financial RAG pipeline in Python...")
    print()

    # Create graph
    g = forge.Graph()

    # Define nodes
    query_input = g.input("market_query")
    equity_retriever = g.retriever("equity_data")
    macro_retriever = g.retriever("macro_data")
    sentiment_retriever = g.retriever("sentiment")

    merger = g.formatter("data_merger")
    analyzer = g.llm("market_analyzer")
    formatter = g.formatter("output_formatter")

    output = g.output("investment_signal")

    print("    ├─ Input nodes: query")
    print("    ├─ Retrieval nodes: equity, macro, sentiment (parallel)")
    print("    ├─ Processing: merger → analyzer → formatter")
    print("    └─ Output: investment_signal")
    print()

    # Build connections
    print("[*] Connecting pipeline...")

    # Query to retrievers
    g.connect(query_input, equity_retriever)
    g.connect(query_input, macro_retriever)
    g.connect(query_input, sentiment_retriever)

    # Retrievers to merger
    g.connect(equity_retriever, merger)
    g.connect(macro_retriever, merger)
    g.connect(sentiment_retriever, merger)

    # Analysis path
    g.connect(query_input, analyzer)
    g.connect(merger, analyzer)
    g.connect(analyzer, formatter)
    g.connect(formatter, output)

    print(f"    ✓ Connected {len(g.edges)} edges")
    print()

    # Compile
    print("[*] Compiling pipeline...")
    g.compile()
    print(f"    ✓ Graph compiled: {g}")
    print()

    # Execute
    print("[*] Creating executor...")
    executor = forge.Executor(g)
    print("    ✓ Executor created")
    print()

    print("[*] Running pipeline...")
    test_query = "Given current market conditions, what's your investment outlook?"
    print(f"    Query: {test_query}")
    print()

    result = executor.run("market_query", test_query)
    print("    ✓ Execution complete")
    print()

    print("=" * 60)
    print("RESULT")
    print("=" * 60)
    print(result.data.decode('utf-8'))
    print()

    # Parallel execution
    print("[*] Creating parallel executor (Phase 3)...")
    parallel_executor = forge.ParallelExecutor(g, num_threads=4)
    print(f"    ✓ {parallel_executor}")
    print()

    print("[✓] Python example completed successfully!")
    print()
    print("Next:")
    print("  • Phase 3: Enable true parallel execution with OpenMP")
    print("  • Phase 4: Implement operator fusion and memory optimization")
    print("  • Phase 5: Full C++ Python bindings with pybind11")


if __name__ == "__main__":
    main()
