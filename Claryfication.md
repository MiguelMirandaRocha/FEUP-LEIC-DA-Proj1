All,

Some of you asked for a clarification about some aspects of the project. Here are my answers. Beyond these, use common sense and exercise your own judgment regarding your choices.

Hope this helps.

Pedro C. Diniz

1. Role of the parameters PrimaryReviewerExpertise, SecondaryReviewerExpertise, PrimarySubmissionDomain and SecondarySubmissionDomain

The GenerateAssignments will only have values 0, 1 and 2 will be used. You are not expected to implement with value = 3.

The Primary/Secondary fields (whenever applicable) are defined for each Reviewer and Submission.

2 Risk Analysis with K > 1
Only values 0 or 1 will be exercised in this project. The objective is to identify which 1 (in case K =1 ) if delinquent, will make the review assignment impossible. For K = 2 (and beyond) the idea would be to identify which K Reviewers would preclude a successful assignment of reviews.


3. Partial Assignment
   In case the algorithm cannot successfully assign reviewers to submission, if needs only to output a warning message. Think about the complexity of your implementation if you wanted to be more specific.
