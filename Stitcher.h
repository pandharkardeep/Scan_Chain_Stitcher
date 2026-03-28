#pragma once
#include "FlipFlop.h"
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>

class Stitcher {
public:
    // Add a flip flop to the design
    void addFlipFlop(const FlipFlop& ff);
    
    // Add an ordering constraint: 'before_id' must come before 'after_id'
    void addConstraint(const std::string& before_id, const std::string& after_id);
    
    // Stitch the scan chain and return the ordered list of flip-flops
    std::vector<FlipFlop> stitch();
    
    // Helper to calculate total Manhattan distance of the chain
    int calculateWirelength(const std::vector<FlipFlop>& chain) const;

    // Optimize an existing scan chain using local search
    void optimizeChain(std::vector<FlipFlop>& chain) const;

private:
    std::unordered_map<std::string, FlipFlop> flipFlops_;
    
    // Adjacency list for constraints: adjList_[A] contains B if A -> B
    std::unordered_map<std::string, std::vector<std::string>> adjList_;
    
    // Reverse adjacency list: revAdjList_[B] contains A if A -> B
    std::unordered_map<std::string, std::vector<std::string>> revAdjList_;
    
    // In-degree tracking for dependency checking
    std::unordered_map<std::string, int> inDegree_;

    bool hasCycle() const;
    int manhattanDistance(const FlipFlop& a, const FlipFlop& b) const;
};
