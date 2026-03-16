#ifndef NODE_INFO_H
#define NODE_INFO_H

/**
 * @ingroup FlowAlgorithm
 * @brief Tag struct used as the node type T in Graph<NodeInfo>.
 *
 * Carries the role and original CSV identifier of each vertex in the flow network,
 * avoiding the need for parallel index arrays when interpreting flow results.
 */
struct NodeInfo {
    /** @brief Role of this vertex in the three-layer flow network. */
    enum Type {
        SOURCE,         ///< The single entry point (Super-Source) 
        SINK,           ///< The single exit point (Super-Sink)
        SUBMISSION,     ///< A vertex representing a paper to be reviewed
        REVIEWER        ///< A vertex representing a person who reviews papers
    };

    Type type; ///< Role of this vertex.
    int  id;   ///< Original submission or reviewer ID from the CSV; 0 for SOURCE and SINK.

    /// @brief Two NodeInfo values are equal when they represent the same network vertex.
    bool operator==(const NodeInfo& o) const { return type == o.type && id == o.id; }
};

#endif