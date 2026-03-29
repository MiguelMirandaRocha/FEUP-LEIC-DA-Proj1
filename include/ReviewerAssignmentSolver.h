#ifndef FLOW_SOLVER_H
#define FLOW_SOLVER_H

#include <map>
#include <vector>
#include "Types.h"
#include "NodeInfo.h"
#include "Graph.h"

using namespace std;

/**
 * @brief Solver for the reviewer assignment problem using max-flow.
 *
 * This class builds a flow network where:
 * - submissions are connected to reviewers
 * - capacities enforce the assignment constraints
 *
 * It then runs the Edmonds-Karp algorithm to find a valid assignment.
 */
class ReviewerAssignmentSolver {
public:
    /**
     * @brief Constructor.
     *
     * @param submissions List of submissions.
     * @param reviewers List of reviewers.
     * @param params Problem parameters (min/max reviews, etc.).
     * @param control Control settings (GenerateAssignments, RiskAnalysis, etc.).
     */
    ReviewerAssignmentSolver(const vector<Submission>& submissions,
                             const vector<Reviewer>& reviewers,
                             const Parameters& params,
                             const ControlSettings& control);

    /**
     * @brief Runs the assignment algorithm.
     *
     * Builds the flow network, runs max-flow,
     * and extracts the final assignments.
     *
     * @return true if a full assignment was found, false otherwise.
     */
    bool solve();

    /// @brief Returns the computed assignments.
    vector<Assignment> getAssignments() const;

    /// @brief Returns missing review information (if any).
    vector<MissingReview> getMissingReviews() const;

    /**
     * @brief Identifies risky reviewers using a counting argument (primary domains only).
     *
     * For each domain D, checks if removing any one reviewer makes the total capacity
     * insufficient: (|reviewers_D| - 1) * MaxReviewsPerReviewer < |submissions_D| * MinReviewsPerSubmission.
     * If so, every reviewer in D is risky. No flow computation needed.
     *
     * @note Only valid when GenerateAssignments <= 1 (primary domains only).
     *       Secondary expertise breaks the per-domain decomposition and requires the flow-based approach.
     *
     * @return Sorted vector of risky reviewer IDs (empty if none).
     * @complexity O(R log R) dominated by the final sort.
     */
    vector<int> computeRiskyReviewers();

private:
    Graph<NodeInfo> graph; ///< Flow network

    vector<Submission> submissions;
    vector<Reviewer> reviewers;
    Parameters params;
    ControlSettings control;

    vector<Assignment> assignments;
    vector<MissingReview> missingReviews;
    int maxFlow = 0;

    NodeInfo source{NodeInfo::SOURCE, 0}; ///< Source node
    NodeInfo sink{NodeInfo::SINK, 0};     ///< Sink node

    map<pair<int,int>, int> matchedDomains; ///< (submissionId, reviewerId) -> domain used for the edge

    /**
     * @brief Builds the flow network.
     *
     * Creates all vertices and edges needed for the max-flow problem.
     */
    void buildFlowNetwork();

    /// @brief Resets visited flags and paths before BFS.
    void resetVisitedAndPath();

    /**
     * @brief Finds an augmenting path using BFS.
     *
     * @return true if a path to sink was found.
     */
    bool findAugmentingPathBFS();

    /**
     * @brief Computes the bottleneck capacity of the current path.
     *
     * @return Minimum residual capacity along the path.
     */
    int computePathResidualCapacity() const;

    /**
     * @brief Updates flow along the current augmenting path.
     *
     * @param pathFlow Flow to add along the path.
     */
    void augmentFlowAlongCurrentPath(int pathFlow);

    /**
     * @brief Runs the Edmonds-Karp algorithm.
     *
     * @return Maximum flow value.
     */
    int maxflow();

    /// @brief Extracts assignments from the final flow.
    void extractAssignments();

    /// @brief Computes which submissions are missing reviews.
    void computeMissingReviews();

    /// @brief Resets flow to 0 on every edge including reverse edges.
    void resetFlows();

    /// @brief Sets the reviewer->sink edge capacity to 0, effectively removing the reviewer.
    void disableReviewer(int reviewerId);

    /// @brief Restores the reviewer->sink edge capacity to params.maxReviewsPerReviewer.
    void enableReviewer(int reviewerId);

    /**
     * @brief Flow-based risk analysis used when GenerateAssignments >= 2.
     *
     * For each reviewer: disables them, resets all flows, re-runs Edmonds-Karp,
     * and marks them risky if the resulting flow is below the required flow.
     * Restores the graph to a clean state afterwards.
     *
     * @return Sorted vector of risky reviewer IDs.
     * @complexity O(R * V * E^2)
     */
    vector<int> computeRiskyReviewersFlowBased();
};

#endif