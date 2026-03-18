#include "FlowSolver.h"

#include <queue>
#include <algorithm>

using namespace std;

FlowSolver::FlowSolver(const vector<Submission>& submissions,
                       const vector<Reviewer>& reviewers,
                       const Parameters& params)
    : submissions(submissions), reviewers(reviewers), params(params) {}

bool FlowSolver::solve() {
    assignments.clear();
    missingReviews.clear();
    maxFlow = 0;

    buildPrimaryOnlyNetwork();
    maxFlow = edmondsKarp();

    extractAssignments();

    int requiredFlow = static_cast<int>(submissions.size()) * params.minReviewsPerSubmission;
    if (maxFlow < requiredFlow) {
        computeMissingReviews();
        return false;
    }

    return true;
}

vector<Assignment> FlowSolver::getAssignments() const {
    return assignments;
}

vector<MissingReview> FlowSolver::getMissingReviews() const {
    return missingReviews;
}

int FlowSolver::getMaxFlow() const {
    return maxFlow;
}

void FlowSolver::buildPrimaryOnlyNetwork() {
    graph.addVertex(source);
    graph.addVertex(sink);

    for (const Submission& s : submissions) {
        graph.addVertex({NodeInfo::SUBMISSION, s.id});
    }

    for (const Reviewer& r : reviewers) {
        graph.addVertex({NodeInfo::REVIEWER, r.id});
    }

    // source -> submission
    for (const Submission& s : submissions) {
        graph.addResidualEdge(source,
                              {NodeInfo::SUBMISSION, s.id},
                              params.minReviewsPerSubmission);
    }

    // submission -> reviewer (only matching primary domain/expertise)
    for (const Submission& s : submissions) {
        for (const Reviewer& r : reviewers) {
            if (s.primaryTopic == r.primaryExpertise) {
                graph.addResidualEdge({NodeInfo::SUBMISSION, s.id},
                                      {NodeInfo::REVIEWER, r.id},
                                      1);
            }
        }
    }

    // reviewer -> sink
    for (const Reviewer& r : reviewers) {
        graph.addResidualEdge({NodeInfo::REVIEWER, r.id},
                              sink,
                              params.maxReviewsPerReviewer);
    }
}

void FlowSolver::resetVisitedAndPath() {
    for (auto v : graph.getVertexSet()) {
        v->setVisited(false);
        v->setPath(nullptr);
    }
}

bool FlowSolver::bfs() {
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
            double residual = e->getWeight() - e->getFlow();

            if (!v->isVisited() && residual > 0) {
                v->setVisited(true);
                v->setPath(e);
                q.push(v);

                if (v == t) return true;
            }
        }
    }

    return false;
}

int FlowSolver::edmondsKarp() {
    int totalFlow = 0;
    auto t = graph.findVertex(sink);

    while (bfs()) {
        double bottleneck = INF;

        // find bottleneck
        for (auto v = t; v->getInfo() != source; ) {
            Edge<NodeInfo>* e = v->getPath();
            bottleneck = min(bottleneck, e->getWeight() - e->getFlow());
            v = e->getOrig();
        }

        int pathFlow = static_cast<int>(bottleneck);

        // augment flow
        for (auto v = t; v->getInfo() != source; ) {
            Edge<NodeInfo>* e = v->getPath();
            e->setFlow(e->getFlow() + pathFlow);
            e->getReverse()->setFlow(e->getReverse()->getFlow() - pathFlow);
            v = e->getOrig();
        }

        totalFlow += pathFlow;
    }

    return totalFlow;
}

void FlowSolver::extractAssignments() {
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

    sort(assignments.begin(), assignments.end(),
         [](const Assignment& a, const Assignment& b) {
             if (a.submissionId != b.submissionId)
                 return a.submissionId < b.submissionId;
             return a.reviewerId < b.reviewerId;
         });
}

void FlowSolver::computeMissingReviews() {
    missingReviews.clear();

    for (const Submission& s : submissions) {
        auto submissionVertex = graph.findVertex({NodeInfo::SUBMISSION, s.id});
        if (submissionVertex == nullptr) continue;

        int assigned = 0;

        // look at reverse edge or source incoming edge
        for (auto e : submissionVertex->getIncoming()) {
            if (e->getOrig()->getInfo() == source) {
                assigned = static_cast<int>(e->getFlow());
                break;
            }
        }

        int missing = params.minReviewsPerSubmission - assigned;
        if (missing > 0) {
            MissingReview mr;
            mr.submissionId = s.id;
            mr.domain = s.primaryTopic;
            mr.missingCount = missing;
            missingReviews.push_back(mr);
        }
    }

    sort(missingReviews.begin(), missingReviews.end(),
         [](const MissingReview& a, const MissingReview& b) {
             if (a.submissionId != b.submissionId)
                 return a.submissionId < b.submissionId;
             return a.domain < b.domain;
         });
}

const Submission* FlowSolver::findSubmissionById(int id) const {
    for (const auto& s : submissions) {
        if (s.id == id) return &s;
    }
    return nullptr;
}

const Reviewer* FlowSolver::findReviewerById(int id) const {
    for (const auto& r : reviewers) {
        if (r.id == id) return &r;
    }
    return nullptr;
}