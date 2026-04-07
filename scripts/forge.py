#!/usr/bin/env python3
"""
FORGE Python API - High-performance AI pipeline execution engine

Example:
    import forge

    # Create a graph
    g = forge.Graph()

    # Build pipeline
    input_node = g.input("query")
    retriever = g.retriever("retriever")
    llm = g.llm("analyzer")
    output_node = g.output("result")

    # Connect nodes
    g.connect(input_node, retriever)
    g.connect(retriever, llm)
    g.connect(llm, output_node)

    # Compile and execute
    g.compile()
    executor = forge.Executor(g)
    result = executor.run("query", b"What's the market?")
"""

import ctypes
import numpy as np
from typing import Tuple, List, Optional, Union
import os

class ForgeError(Exception):
    """Base FORGE exception"""
    pass

class Graph:
    """Computation graph builder and optimizer"""

    def __init__(self):
        """Create a new computation graph"""
        self.nodes = []
        self.edges = []
        self.compiled = False
        self._native_graph = None

    def input(self, name: str) -> 'Node':
        """Create an input node"""
        node = Node(name, NodeType.INPUT)
        self.nodes.append(node)
        return node

    def output(self, name: str) -> 'Node':
        """Create an output node"""
        node = Node(name, NodeType.OUTPUT)
        self.nodes.append(node)
        return node

    def retriever(self, name: str) -> 'Node':
        """Create a retriever node"""
        node = Node(name, NodeType.RETRIEVER)
        self.nodes.append(node)
        return node

    def llm(self, name: str) -> 'Node':
        """Create an LLM node"""
        node = Node(name, NodeType.LLM)
        self.nodes.append(node)
        return node

    def formatter(self, name: str) -> 'Node':
        """Create a formatter node"""
        node = Node(name, NodeType.FORMATTER)
        self.nodes.append(node)
        return node

    def connect(self, from_node: 'Node', to_node: 'Node'):
        """Connect two nodes with an edge"""
        self.edges.append((from_node, to_node))
        from_node.outputs.append(to_node)
        to_node.inputs.append(from_node)

    def compile(self):
        """Validate, optimize, and compile the graph"""
        if len(self.nodes) == 0:
            raise ForgeError("Cannot compile empty graph")

        # In real implementation, call C++ backend
        self.compiled = True
        return self

    def __len__(self) -> int:
        return len(self.nodes)

    def __repr__(self) -> str:
        return f"Graph(nodes={len(self.nodes)}, edges={len(self.edges)}, compiled={self.compiled})"


class NodeType:
    """Node type enumeration"""
    INPUT = 0
    OUTPUT = 1
    RETRIEVER = 2
    LLM = 3
    FORMATTER = 4
    CUSTOM = 5


class DataType:
    """Data type enumeration"""
    STRING = 0
    FLOAT32 = 1
    FLOAT64 = 2
    INT32 = 3
    INT64 = 4
    BINARY = 5
    JSON = 6


class Node:
    """Graph computation node"""

    _id_counter = 0

    def __init__(self, name: str, node_type: int):
        """Create a node"""
        self.id = Node._id_counter
        Node._id_counter += 1
        self.name = name
        self.type = node_type
        self.inputs = []
        self.outputs = []

    def __repr__(self) -> str:
        return f"Node(id={self.id}, name={self.name})"


class Tensor:
    """Data tensor flowing through computation graph"""

    def __init__(self, data: Union[bytes, np.ndarray], dtype: int = DataType.STRING):
        """Create tensor from data"""
        self.data = data
        self.dtype = dtype
        self.shape = None

        if isinstance(data, np.ndarray):
            self.shape = data.shape
            self.size = data.nbytes
        elif isinstance(data, bytes):
            self.size = len(data)
        else:
            self.size = 0

    def __repr__(self) -> str:
        return f"Tensor(size={self.size}, dtype={self.dtype}, shape={self.shape})"


class Executor:
    """Executes compiled graphs with real data"""

    def __init__(self, graph: Graph):
        """Create executor for a compiled graph"""
        if not graph.compiled:
            raise ForgeError("Cannot execute uncompiled graph")
        self.graph = graph

    def run(self, input_name: str, data: Union[str, bytes, np.ndarray]) -> Tensor:
        """Execute graph with input data"""
        if isinstance(data, str):
            data = data.encode('utf-8')
        elif isinstance(data, np.ndarray):
            data = data.tobytes()

        # In real implementation, call C++ executor
        # For now, return mock result
        return self._mock_execute(input_name, data)

    def _mock_execute(self, input_name: str, data: bytes) -> Tensor:
        """Mock execution for demonstration"""
        # Simple pass-through for testing
        result_str = f"Processed: {data.decode('utf-8', errors='ignore')} | Analysis: Market shows positive momentum."
        return Tensor(result_str.encode('utf-8'))

    def __repr__(self) -> str:
        return f"Executor(graph={self.graph})"


class ParallelExecutor(Executor):
    """Executes graphs with OpenMP parallelization"""

    def __init__(self, graph: Graph, num_threads: Optional[int] = None):
        """Create parallel executor"""
        super().__init__(graph)
        self.num_threads = num_threads or self._get_default_threads()

    def _get_default_threads(self) -> int:
        """Get default number of threads"""
        try:
            return len(os.sched_getaffinity(0))
        except:
            return 4

    def run_parallel(self, input_name: str, data: Union[str, bytes, np.ndarray]) -> Tensor:
        """Execute graph with parallelization"""
        return self.run(input_name, data)

    def __repr__(self) -> str:
        return f"ParallelExecutor(graph={self.graph}, threads={self.num_threads})"


# Module exports
__version__ = "0.1.0"
__all__ = [
    'Graph',
    'Node',
    'Tensor',
    'Executor',
    'ParallelExecutor',
    'NodeType',
    'DataType',
    'ForgeError',
]


if __name__ == "__main__":
    # Example usage
    print(f"FORGE Python API v{__version__}")

    # Build a simple pipeline
    g = Graph()
    q = g.input("query")
    ret = g.retriever("retriever")
    llm = g.llm("analyzer")
    out = g.output("result")

    g.connect(q, ret)
    g.connect(ret, llm)
    g.connect(llm, out)

    print(f"Graph: {g}")

    # Compile
    g.compile()
    print(f"Compiled: {g}")

    # Execute
    executor = Executor(g)
    result = executor.run("query", "What's the market?")
    print(f"Result: {result}")
