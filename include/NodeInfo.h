#ifndef NODE_INFO_H
#define NODE_INFO_H

struct NodeInfo {
    enum Type { SOURCE, SINK, SUBMISSION, REVIEWER };
    Type type;
    int id;  // original submission/reviewer id; 0 for SOURCE and SINK

    bool operator==(const NodeInfo& o) const { return type == o.type && id == o.id; }
};

#endif