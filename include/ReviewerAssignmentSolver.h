#ifndef FLOW_SOLVER_H
#define FLOW_SOLVER_H

#include <vector>
#include "Types.h"
#include "NodeInfo.h"
#include "Graph.h"

using namespace std;

/**
 * @defgroup FlowAlgorithm Flow Algorithm
 * @brief Max-flow based solver for Task 2.1.
 */
class ReviewerAssignmentSolver {
public:
    ReviewerAssignmentSolver(const std::vector<Submission>& submissions,
                             const std::vector<Reviewer>& reviewers,
                             const Parameters& params);

    bool solve();

    vector<Assignment> getAssignments() const;
    vector<MissingReview> getMissingReviews() const;
    int getMaxFlow() const;

private:
    Graph<NodeInfo> graph;
    vector<Submission> submissions;
    vector<Reviewer> reviewers;
    Parameters params;

    vector<Assignment> assignments;
    vector<MissingReview> missingReviews;
    int maxFlow = 0;

    NodeInfo source{NodeInfo::SOURCE, 0};
    NodeInfo sink{NodeInfo::SINK, 0};

    void buildFlowNetwork();
    void resetVisitedAndPath();
    bool findAugmentingPathBFS();
    int computePathResidualCapacity() const;
    void augmentFlowAlongCurrentPath(int pathFlow);
    int edmondsKarp();

    void extractAssignments();
    void computeMissingReviews();
};

#endif