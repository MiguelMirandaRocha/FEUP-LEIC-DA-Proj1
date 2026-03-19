#include "ReviewerAssignmentSolver.h"

#include <queue>
#include <algorithm>

ReviewerAssignmentSolver::ReviewerAssignmentSolver(
    const std::vector<Submission>& submissions,
    const std::vector<Reviewer>& reviewers,
    const Parameters& params)
    : submissions(submissions), reviewers(reviewers), params(params) {}

bool ReviewerAssignmentSolver::solve() {
    assignments.clear();
    missingReviews.clear();
    maxFlow = 0;

    buildFlowNetwork();
    maxFlow = edmondsKarp();
    extractAssignments();

    int requiredFlow = static_cast<int>(submissions.size()) * params.minReviewsPerSubmission;
    if (maxFlow < requiredFlow) {
        computeMissingReviews();
        return false;
    }

    return true;
}

std::vector<Assignment> ReviewerAssignmentSolver::getAssignments() const {
    return assignments;
}

std::vector<MissingReview> ReviewerAssignmentSolver::getMissingReviews() const {
    return missingReviews;
}

int ReviewerAssignmentSolver::getMaxFlow() const {
    return maxFlow;
}

void ReviewerAssignmentSolver::buildFlowNetwork() {
    graph.addVertex(source);
    graph.addVertex(sink);

    for (const Submission& s : submissions) {
        graph.addVertex({NodeInfo::SUBMISSION, s.id});
    }

    for (const Reviewer& r : reviewers) {
        graph.addVertex({NodeInfo::REVIEWER, r.id});
    }

    for (const Submission& s : submissions) {
        graph.addResidualEdge(source,
                              {NodeInfo::SUBMISSION, s.id},
                              params.minReviewsPerSubmission);
    }

    for (const Submission& s : submissions) {
        for (const Reviewer& r : reviewers) {
            if (s.primaryTopic == r.primaryExpertise) {
                graph.addResidualEdge({NodeInfo::SUBMISSION, s.id},
                                      {NodeInfo::REVIEWER, r.id},
                                      1);
            }
        }
    }

    for (const Reviewer& r : reviewers) {
        graph.addResidualEdge({NodeInfo::REVIEWER, r.id},
                              sink,
                              params.maxReviewsPerReviewer);
    }
}

void ReviewerAssignmentSolver::resetVisitedAndPath() {
    for (auto v : graph.getVertexSet()) {
        v->setVisited(false);
        v->setPath(nullptr);
    }
}

bool ReviewerAssignmentSolver::findAugmentingPathBFS() {
    resetVisitedAndPath();

    auto s = graph.findVertex(source);
    auto t = graph.findVertex(sink);

    if (s == nullptr || t == nullptr) return false;

    std::queue<Vertex<NodeInfo>*> q;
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

int ReviewerAssignmentSolver::computePathResidualCapacity() const {
    auto t = graph.findVertex(sink);
    double bottleneck = INF;

    for (auto v = t; v->getInfo() != source; v = v->getPath()->getOrig()) {
        Edge<NodeInfo>* e = v->getPath();
        bottleneck = std::min(bottleneck, e->getWeight() - e->getFlow());
    }

    return static_cast<int>(bottleneck);
}

void ReviewerAssignmentSolver::augmentFlowAlongCurrentPath(int pathFlow) {
    auto t = graph.findVertex(sink);

    for (auto v = t; v->getInfo() != source; v = v->getPath()->getOrig()) {
        Edge<NodeInfo>* e = v->getPath();
        e->setFlow(e->getFlow() + pathFlow);
        e->getReverse()->setFlow(e->getReverse()->getFlow() - pathFlow);
    }
}

int ReviewerAssignmentSolver::edmondsKarp() {
    int totalFlow = 0;

    while (findAugmentingPathBFS()) {
        int bottleneck = computePathResidualCapacity();
        augmentFlowAlongCurrentPath(bottleneck);
        totalFlow += bottleneck;
    }

    return totalFlow;
}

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
                a.matchedDomain = s.primaryTopic;
                assignments.push_back(a);
            }
        }
    }

    std::sort(assignments.begin(), assignments.end(),
              [](const Assignment& a, const Assignment& b) {
                  if (a.submissionId != b.submissionId)
                      return a.submissionId < b.submissionId;
                  return a.reviewerId < b.reviewerId;
              });
}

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

    std::sort(missingReviews.begin(), missingReviews.end(),
              [](const MissingReview& a, const MissingReview& b) {
                  if (a.submissionId != b.submissionId)
                      return a.submissionId < b.submissionId;
                  return a.domain < b.domain;
              });
}