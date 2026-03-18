#ifndef FLOW_SOLVER_H
#define FLOW_SOLVER_H

#include <vector>
#include "Types.h"
#include "NodeInfo.h"
#include "../include/Graph.h"

using namespace std;

/**
 * @defgroup FlowAlgorithm Flow Algorithm
 * @brief Max-flow based solver for Task 2.1.
 */
class FlowSolver {
public:
    FlowSolver(const vector<Submission>& submissions,
               const vector<Reviewer>& reviewers,
               const Parameters& params);

    /**
     * @brief Builds the primary-only flow network and runs Edmonds-Karp.
     * @return true if a full feasible assignment exists, false otherwise.
     */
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

    void buildPrimaryOnlyNetwork();
    bool bfs();
    int edmondsKarp();
    void resetVisitedAndPath();
    void extractAssignments();
    void computeMissingReviews();

    const Submission* findSubmissionById(int id) const;
    const Reviewer* findReviewerById(int id) const;
};

#endif