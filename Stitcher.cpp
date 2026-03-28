#include "Stitcher.h"
#include <cmath>
#include <stdexcept>
#include <queue>
#include <iostream>
#include <limits>
#include <algorithm>

void Stitcher::addFlipFlop(const FlipFlop& ff) {
    if (flipFlops_.find(ff.id) == flipFlops_.end()) {
        flipFlops_[ff.id] = ff;
        inDegree_[ff.id] = 0;
        // Ensure standard map entries exist
        auto it = adjList_.find(ff.id);
        if (it == adjList_.end()) {
            adjList_[ff.id] = std::vector<std::string>();
        }
        auto rit = revAdjList_.find(ff.id);
        if (rit == revAdjList_.end()) {
            revAdjList_[ff.id] = std::vector<std::string>();
        }
    }
}

void Stitcher::addConstraint(const std::string& before_id, const std::string& after_id) {
    if (flipFlops_.find(before_id) == flipFlops_.end() || flipFlops_.find(after_id) == flipFlops_.end()) {
        throw std::invalid_argument("Constraint nodes must be added first.");
    }
    adjList_[before_id].push_back(after_id);
    revAdjList_[after_id].push_back(before_id);
    inDegree_[after_id]++;
}

bool Stitcher::hasCycle() const {
    std::unordered_map<std::string, int> inDegreeCopy = inDegree_;
    std::queue<std::string> q;
    for (const auto& pair : inDegreeCopy) {
        if (pair.second == 0) q.push(pair.first);
    }
    
    size_t processed = 0;
    while (!q.empty()) {
        std::string u = q.front();
        q.pop();
        processed++;
        
        auto it = adjList_.find(u);
        if (it != adjList_.end()) {
            for (const std::string& v : it->second) {
                if (--inDegreeCopy[v] == 0) {
                    q.push(v);
                }
            }
        }
    }
    return processed != flipFlops_.size();
}

int Stitcher::manhattanDistance(const FlipFlop& a, const FlipFlop& b) const {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

std::vector<FlipFlop> Stitcher::stitch() {
    if (hasCycle()) {
        throw std::runtime_error("Cycle detected in constraints graph.");
    }

    std::vector<FlipFlop> chain;
    std::unordered_map<std::string, int> currentInDegree = inDegree_;
    std::unordered_set<std::string> available;
    
    for (const auto& pair : currentInDegree) {
        if (pair.second == 0) {
            available.insert(pair.first);
        }
    }

    FlipFlop currentPos("", 0, 0); // Start at abstract origin, but distances only calculate on the next step
    bool isFirst = true;

    while (!available.empty()) {
        std::string best_id;
        int min_dist = std::numeric_limits<int>::max();

        for (const std::string& id : available) {
            const FlipFlop& ff = flipFlops_.at(id);
            int dist = isFirst ? 0 : manhattanDistance(currentPos, ff);
            
            // Tie-breaking by shortest distance, then lexicographically
            if (dist < min_dist || (dist == min_dist && id < best_id)) {
                min_dist = dist;
                best_id = id;
            }
        }

        const FlipFlop& best_ff = flipFlops_.at(best_id);
        chain.push_back(best_ff);
        currentPos = best_ff;
        isFirst = false;

        available.erase(best_id);
        
        auto it = adjList_.find(best_id);
        if (it != adjList_.end()) {
            for (const std::string& v : it->second) {
                if (--currentInDegree[v] == 0) {
                    available.insert(v);
                }
            }
        }
    }

    // In a fully connected graph or graph with multiple disconnected components
    // checking if all flips-flops were added ensures no stray unresolved nodes
    if (chain.size() != flipFlops_.size()) {
       throw std::runtime_error("Failed to stitch all flip-flops, likely disjoint cycles.");
    }

    return chain;
}

int Stitcher::calculateWirelength(const std::vector<FlipFlop>& chain) const {
    if (chain.empty()) return 0;
    int total_dist = 0;
    for (size_t i = 0; i < chain.size() - 1; ++i) {
        total_dist += manhattanDistance(chain[i], chain[i+1]);
    }
    return total_dist;
}

void Stitcher::optimizeChain(std::vector<FlipFlop>& chain) const {
    if (chain.empty()) return;

    bool improved = true;
    int max_iterations = 100;
    int iter = 0;

    while (improved && iter < max_iterations) {
        improved = false;
        iter++;

        for (size_t i = 0; i < chain.size(); ++i) {
            std::string current_id = chain[i].id;
            
            // Find valid window [min_idx, max_idx]
            size_t min_idx = 0;
            size_t max_idx = chain.size() - 1;

            auto revIt = revAdjList_.find(current_id);
            if (revIt != revAdjList_.end() && !revIt->second.empty()) {
                for (const auto& pred : revIt->second) {
                    for (size_t k = 0; k < chain.size(); ++k) {
                        if (chain[k].id == pred) {
                            if (k >= min_idx) min_idx = k + 1;
                            break;
                        }
                    }
                }
            }

            auto it = adjList_.find(current_id);
            if (it != adjList_.end() && !it->second.empty()) {
                for (const auto& succ : it->second) {
                    for (size_t k = 0; k < chain.size(); ++k) {
                        if (chain[k].id == succ) {
                            if (k <= max_idx) max_idx = k > 0 ? k - 1 : 0;
                            break;
                        }
                    }
                }
            }

            int current_len = calculateWirelength(chain);
            int best_improvement = 0;
            size_t best_j = i;

            if (min_idx <= max_idx) {
                for (size_t j = min_idx; j <= max_idx; ++j) {
                    if (i == j) continue;

                    std::vector<FlipFlop> temp = chain;
                    FlipFlop to_move = temp[i];
                    temp.erase(temp.begin() + i);
                    temp.insert(temp.begin() + j, to_move);

                    int new_len = calculateWirelength(temp);
                    int improvement = current_len - new_len;

                    if (improvement > best_improvement) {
                        best_improvement = improvement;
                        best_j = j;
                    }
                }
            }

            if (best_improvement > 0) {
                FlipFlop to_move = chain[i];
                chain.erase(chain.begin() + i);
                chain.insert(chain.begin() + best_j, to_move);
                improved = true;
                break; // Restart loop so indices aren't messed up
            }
        }
    }
}
