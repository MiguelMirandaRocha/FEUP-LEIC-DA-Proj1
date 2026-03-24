#ifndef NODE_INFO_H
#define NODE_INFO_H

/**
 * @brief Small struct used to identify vertices in the flow graph.
 *
 * Each vertex in the graph has:
 * - a type (source, sink, submission or reviewer)
 * - an id
 *
 * This makes it easier to know what each graph node represents.
 */
struct NodeInfo {
    /**
     * @brief Possible roles of a vertex in the flow network.
     */
    enum Type {
        SOURCE,     ///< Source node of the flow graph
        SINK,       ///< Sink node of the flow graph
        SUBMISSION, ///< Node representing a submission
        REVIEWER    ///< Node representing a reviewer
    };

    Type type; ///< Kind of node
    int id;    ///< Original id from the input file (0 for source and sink)

    /**
     * @brief Checks if two NodeInfo objects are equal.
     *
     * They are equal if both the type and id match.
     *
     * @param o Other NodeInfo to compare with.
     * @return true if equal, false otherwise.
     */
    bool operator==(const NodeInfo& o) const {
        return type == o.type && id == o.id;
    }

    /**
     * @brief Checks if two NodeInfo objects are different.
     *
     * @param o Other NodeInfo to compare with.
     * @return true if different, false otherwise.
     */
    bool operator!=(const NodeInfo& o) const {
        return !(*this == o);
    }
};

#endif