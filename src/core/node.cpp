#include "node.h"
#include <algorithm>
#include <sstream>

namespace forge {

uint64_t Node::next_id_ = 1;

Node::Node(const std::string& name, NodeType type)
    : id_(next_id_++),
      name_(name),
      type_(type) {}

void Node::add_input(Node* node) {
    if (node == nullptr) return;
    if (std::find(inputs_.begin(), inputs_.end(), node) == inputs_.end()) {
        inputs_.push_back(node);
    }
}

void Node::add_output(Node* node) {
    if (node == nullptr) return;
    if (std::find(outputs_.begin(), outputs_.end(), node) == outputs_.end()) {
        outputs_.push_back(node);
    }
}

std::string Node::debug_info() const {
    std::ostringstream oss;
    oss << "Node(id=" << id_ << ", name='" << name_ << "', type="
        << node_type_to_string(type_) << ", inputs=" << inputs_.size()
        << ", outputs=" << outputs_.size() << ")";
    return oss.str();
}

// ============================================================================
// InputNode Implementation
// ============================================================================

InputNode::InputNode(const std::string& name)
    : Node(name, NodeType::INPUT) {}

// ============================================================================
// OutputNode Implementation
// ============================================================================

OutputNode::OutputNode(const std::string& name)
    : Node(name, NodeType::OUTPUT) {}

} // namespace forge
