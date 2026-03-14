#ifndef TYPES_H
#define TYPES_H

#include <string>

struct Submission {
    int id;
    std::string title;
    std::string authors;
    std::string email;
    
    // 1..K
    int primaryTopic;   
    
     // 0 if absent
    int secondaryTopic; 
};

struct Reviewer {
    int id;
    std::string name;
    std::string email;
    
    // 1..K
    int primaryExpertise;  
    
    // 0 if absent
    int secondaryExpertise;  
};

struct Parameters {
    int minReviewsPerSubmission;  // source→submission capacity; minimum reviewers per paper
    int maxReviewsPerReviewer;    // reviewer→sink capacity; maximum papers per reviewer

    // Flags (1=active, 0=inactive) for which domain combinations form matching edges.
    // T2.1 only uses primary→primary, so these are ignored there; relevant for T2.4.
    int primaryReviewerExpertise;
    int secondaryReviewerExpertise;
    int primarySubmissionDomain;
    int secondarySubmissionDomain;
};

struct ControlSettings {
    // 0: run but don't write; 1: primary only; 2,3: T2.4 variants
    int generateAssignments;    
    
    // 0: none; K>=1: remove K reviewers at a time
    int riskAnalysis; 
    
    std::string outputFileName;
};


struct Assignment {
    int submissionId;
    int reviewerId;
    
    // topic number through which the pair matched
    int matchedDomain;  
};

struct MissingReview {
    int submissionId;
    int domain;
    int missingCount;
};

#endif