#include "ReviewerAssignmentSolver.h"

#include <queue>
#include <algorithm>
using namespace std;

/**
 * @brief Constructor of the solver.
 *
 * It stores the parsed submissions, reviewers and parameters
 * so the assignment can be computed later.
 *
 * @param submissions List of submissions read from the input file.
 * @param reviewers List of reviewers read from the input file.
 * @param params Parameters used in the assignment problem.
 * @param control Control settings for the assignment process.
 */
ReviewerAssignmentSolver::ReviewerAssignmentSolver(
    const vector<Submission>& submissions,
    const vector<Reviewer>& reviewers,
    const Parameters& params,
    const ControlSettings& control)
    : submissions(submissions), reviewers(reviewers), params(params), control(control) {}

/**
 * @brief Runs the whole assignment process.
 *
 * This method:
 * - clears old results
 * - builds the flow network
 * - computes the max flow with Edmonds-Karp
 * - extracts the final assignments
 * - checks if some reviews are still missing
 *
 * @return true if a full assignment is possible, false otherwise.
 */
bool ReviewerAssignmentSolver::solve() {
    assignments.clear();
    missingReviews.clear();
    maxFlow = 0;

    buildFlowNetwork();
    maxFlow = maxflow();
    extractAssignments();

    int requiredFlow = static_cast<int>(submissions.size()) * params.minReviewsPerSubmission;
    if (maxFlow < requiredFlow) {
        computeMissingReviews();
        return false;
    }

    return true;
}

/**
 * @brief Returns the list of assignments found by the solver.
 *
 * Each assignment corresponds to one reviewer being assigned
 * to one submission.
 *
 * @return Vector with the final assignments.
 */
vector<Assignment> ReviewerAssignmentSolver::getAssignments() const {
    return assignments;
}

/**
 * @brief Returns the list of missing reviews.
 *
 * This is only relevant when a full assignment is not possible.
 * It tells which submissions are still missing reviews.
 *
 * @return Vector with the missing review information.
 */
vector<MissingReview> ReviewerAssignmentSolver::getMissingReviews() const {
    return missingReviews;
}

/**
 * @brief Returns the value of the maximum flow.
 *
 * In this problem, the max flow corresponds to the total number
 * of review assignments that were possible.
 *
 * @return Maximum flow value.
 */
int ReviewerAssignmentSolver::getMaxFlow() const {
    return maxFlow;
}

/**
 * @brief Builds the flow network
 *
 * The network is built like this:
 * - source -> submission nodes
 * - submission nodes -> compatible reviewer nodes
 * - reviewer nodes -> sink
 *
 * For this version, only primary submission topic and primary
 * reviewer expertise are considered.
 */
void ReviewerAssignmentSolver::buildFlowNetwork() {
    matchedDomains.clear();

    graph.addVertex(source);
    graph.addVertex(sink);

    for (const Submission& s : submissions) {
        graph.addVertex({NodeInfo::SUBMISSION, s.id});
    }

    for (const Reviewer& r : reviewers) {
        graph.addVertex({NodeInfo::REVIEWER, r.id});
    }

    for (const Submission& s : submissions) {
        graph.addResidualEdge(source, {NodeInfo::SUBMISSION, s.id}, params.minReviewsPerSubmission);
    }

    for (const Submission& s : submissions) {
        for (const Reviewer& r : reviewers) {
            bool primaryMatch = s.primaryTopic == r.primaryExpertise;
            bool secondaryMatch = control.generateAssignments >= 2
                                  && s.secondaryTopic != 0
                                  && s.secondaryTopic == r.primaryExpertise;

            if (primaryMatch) {
                graph.addResidualEdge({NodeInfo::SUBMISSION, s.id}, {NodeInfo::REVIEWER, r.id}, 1);
                matchedDomains[{s.id, r.id}] = s.primaryTopic;
            } else if (secondaryMatch) {
                graph.addResidualEdge({NodeInfo::SUBMISSION, s.id}, {NodeInfo::REVIEWER, r.id}, 1);
                matchedDomains[{s.id, r.id}] = s.secondaryTopic;
            }
        }
    }

    for (const Reviewer& r : reviewers) {
        graph.addResidualEdge({NodeInfo::REVIEWER, r.id}, sink, params.maxReviewsPerReviewer);
    }
}

/**
 * @brief Resets BFS auxiliary fields in all vertices.
 *
 * Before searching for a new augmenting path, all vertices
 * need to be marked as not visited and with no stored path.
 */
void ReviewerAssignmentSolver::resetVisitedAndPath() {
    for (auto v : graph.getVertexSet()) {
        v->setVisited(false);
        v->setPath(nullptr);
    }
}

/**
 * @brief Finds an augmenting path in the residual network using BFS.
 *
 * This is the BFS step of Edmonds-Karp.
 * If the sink is reached, then there is still some path where flow
 * can be increased.
 *
 * @return true if an augmenting path was found, false otherwise.
 */
bool ReviewerAssignmentSolver::findAugmentingPathBFS() {
    resetVisitedAndPath();

    auto s = graph.findVertex(source);
    auto t = graph.findVertex(sink);

    if (s == nullptr || t == nullptr) return false;

    queue<Vertex<NodeInfo>*> q;
    s->setVisited(true);
    q.push(s);

    while (!q.empty()) {
        auto u = q.front();
        q.pop();

        for (auto e : u->getAdj()) {
            auto v = e->getDest();
            double residualCapacity = e->getWeight() - e->getFlow();

            if (!v->isVisited() && residualCapacity > 0) {
                v->setVisited(true);
                v->setPath(e);
                q.push(v);

                if (v == t) {
                    return true;
                }
            }
        }
    }

    return false;
}

/**
 * @brief Computes the bottleneck of the current augmenting path.
 *
 * The bottleneck is the minimum residual capacity along the path
 * from source to sink. It tells how much flow can be added in
 * this iteration.
 *
 * @return Path bottleneck value.
 */
int ReviewerAssignmentSolver::computePathResidualCapacity() const {
    auto t = graph.findVertex(sink);
    double bottleneck = INF;

    for (auto v = t; v->getInfo() != source; v = v->getPath()->getOrig()) {
        Edge<NodeInfo>* e = v->getPath();
        bottleneck = min(bottleneck, e->getWeight() - e->getFlow());
    }

    return static_cast<int>(bottleneck);
}

/**
 * @brief Augments flow along the current augmenting path.
 *
 * After the bottleneck is known, this method updates both:
 * - the forward edges
 * - the reverse edges in the residual graph
 *
 * @param pathFlow Amount of flow to add through the path.
 */
void ReviewerAssignmentSolver::augmentFlowAlongCurrentPath(int pathFlow) {
    auto t = graph.findVertex(sink);

    for (auto v = t; v->getInfo() != source; v = v->getPath()->getOrig()) {
        Edge<NodeInfo>* e = v->getPath();
        e->setFlow(e->getFlow() + pathFlow);
        e->getReverse()->setFlow(e->getReverse()->getFlow() - pathFlow);
    }
}

/**
 * @brief Computes the maximum flow using Edmonds-Karp.
 *
 * While there is an augmenting path in the residual graph,
 * the algorithm:
 * - finds the path bottleneck
 * - augments the flow
 * - adds that value to the total flow
 *
 * @return Maximum flow value.
 */
int ReviewerAssignmentSolver::maxflow() {
    int totalFlow = 0;

    while (findAugmentingPathBFS()) {
        int bottleneck = computePathResidualCapacity();
        augmentFlowAlongCurrentPath(bottleneck);
        totalFlow += bottleneck;
    }

    return totalFlow;
}

/**
 * @brief Extracts the reviewer assignments from the final flow.
 *
 * After max flow is computed, every submission->reviewer edge
 * with positive flow corresponds to one valid assignment.
 *
 * The result is then sorted by submission id and reviewer id.
 */
void ReviewerAssignmentSolver::extractAssignments() {
    assignments.clear();

    for (const Submission& s : submissions) {
        auto submissionVertex = graph.findVertex({NodeInfo::SUBMISSION, s.id});
        if (submissionVertex == nullptr) continue;

        for (auto e : submissionVertex->getAdj()) {
            NodeInfo destInfo = e->getDest()->getInfo();

            if (destInfo.type == NodeInfo::REVIEWER && e->getFlow() > 0) {
                Assignment a;
                a.submissionId = s.id;
                a.reviewerId = destInfo.id;
                a.matchedDomain = matchedDomains[{s.id, destInfo.id}];
                assignments.push_back(a);
            }
        }
    }

    sort(assignments.begin(), assignments.end(), [](const Assignment& a, const Assignment& b) {
        if (a.submissionId != b.submissionId) return a.submissionId < b.submissionId;
        return a.reviewerId < b.reviewerId;
    });
}

/**
 * @brief Computes how many reviews are still missing for each submission.
 *
 * This is used when the maximum flow is not enough to satisfy the
 * minimum required number of reviews per submission.
 *
 * For each submission, this method checks how many reviews were
 * actually assigned and stores the difference.
 */
void ReviewerAssignmentSolver::computeMissingReviews() {
    missingReviews.clear();

    for (const Submission& s : submissions) {
        auto submissionVertex = graph.findVertex({NodeInfo::SUBMISSION, s.id});
        if (submissionVertex == nullptr) continue;

        int assignedReviews = 0;

        for (auto e : submissionVertex->getIncoming()) {
            if (e->getOrig()->getInfo() == source) {
                assignedReviews = static_cast<int>(e->getFlow());
                break;
            }
        }

        int missing = params.minReviewsPerSubmission - assignedReviews;
        if (missing > 0) {
            MissingReview mr;
            mr.submissionId = s.id;
            mr.domain = s.primaryTopic;
            mr.missingCount = missing;
            missingReviews.push_back(mr);
        }
    }

    sort(missingReviews.begin(), missingReviews.end(), [](const MissingReview& a, const MissingReview& b) {
        if (a.submissionId != b.submissionId) return a.submissionId < b.submissionId;
        return a.domain < b.domain;
    });
}

void ReviewerAssignmentSolver::resetFlows() {
    for (auto v : graph.getVertexSet()) {
        for (auto e : v->getAdj()) {
            e->setFlow(0);
        }
    }
}

void ReviewerAssignmentSolver::disableReviewer(int reviewerId) {
    auto rv = graph.findVertex({NodeInfo::REVIEWER, reviewerId});
    if (rv == nullptr) return;
    for (auto e : rv->getAdj()) {
        if (e->getDest()->getInfo() == sink) {
            e->setWeight(0);
            return;
        }
    }
}

void ReviewerAssignmentSolver::enableReviewer(int reviewerId) {
    auto rv = graph.findVertex({NodeInfo::REVIEWER, reviewerId});
    if (rv == nullptr) return;
    for (auto e : rv->getAdj()) {
        if (e->getDest()->getInfo() == sink) {
            e->setWeight(params.maxReviewsPerReviewer);
            return;
        }
    }
}

/**
 * @brief Identifies risky reviewers using a per-domain counting argument.
 *
 * For each domain D, the total required reviews is:
 *   required_D = |submissions_D| * MinReviewsPerSubmission
 *
 * The maximum capacity if one reviewer is absent is:
 *   capacity_D = (|reviewers_D| - 1) * MaxReviewsPerReviewer
 *
 * If capacity_D < required_D, then removing any single reviewer from D
 * makes a full assignment impossible — every reviewer in that domain is risky.
 *
 * This works because all reviewers in the same domain have equal capacity,
 * so the check is symmetric: it doesn't matter which one is removed.
 *
 * @note Only valid for primary-domain-only matching (GenerateAssignments <= 1).
 *       With secondary expertise, the per-domain decomposition breaks down.
 *
 * @complexity O(R log R) — dominated by the final sort.
 */
vector<int> ReviewerAssignmentSolver::computeRiskyReviewers() {
    map<int, int> subCountPerDomain;
    for (const Submission& s : submissions)
        subCountPerDomain[s.primaryTopic]++;

    map<int, vector<int>> reviewersByDomain;
    for (const Reviewer& r : reviewers)
        reviewersByDomain[r.primaryExpertise].push_back(r.id);

    vector<int> risky;

    for (auto& [domain, ids] : reviewersByDomain) {
        int subCount = subCountPerDomain.count(domain) ? subCountPerDomain.at(domain) : 0;
        int required = subCount * params.minReviewsPerSubmission;
        int capacityWithoutOne = (static_cast<int>(ids.size()) - 1) * params.maxReviewsPerReviewer;

        if (capacityWithoutOne < required) {
            for (int id : ids) risky.push_back(id);
        }
    }

    sort(risky.begin(), risky.end());
    return risky;
}