#ifndef EDGE_H
#define EDGE_H

/**
 * @brief Forward declaration of Vertex class.
 */
template <class T>
class Vertex;

/**
 * @brief Represents an edge in a graph.
 *
 * Each edge connects two vertices and has:
 * - a weight (used as capacity in flow problems)
 * - a flow value
 *
 * It also stores a pointer to the reverse edge,
 * which is needed for residual graphs (max-flow).
 */
template <class T>
class Edge {
public:
    /**
     * @brief Constructs an edge.
     *
     * @param orig Origin vertex.
     * @param dest Destination vertex.
     * @param w Edge weight (or capacity).
     */
    Edge(Vertex<T> *orig, Vertex<T> *dest, double w);

    /// @brief Returns destination vertex.
    Vertex<T> * getDest() const;

    /// @brief Returns edge weight (capacity).
    double getWeight() const;

    /// @brief Returns whether the edge is selected (used in some algorithms).
    bool isSelected() const;

    /// @brief Returns origin vertex.
    Vertex<T> * getOrig() const;

    /// @brief Returns reverse edge (used in residual graph).
    Edge<T> *getReverse() const;

    /// @brief Returns current flow in the edge.
    double getFlow() const;

    /// @brief Sets selected flag.
    void setSelected(bool selected);

    /// @brief Sets reverse edge.
    void setReverse(Edge<T> *reverse);

    /// @brief Sets flow value.
    void setFlow(double flow);

    /// @brief Sets edge weight (capacity).
    void setWeight(double weight);

protected:
    Vertex<T> * dest;   ///< Destination vertex
    double weight;      ///< Edge weight (or capacity)

    bool selected = false; ///< Auxiliary flag (used in some algorithms)

    Vertex<T> *orig;    ///< Origin vertex
    Edge<T> *reverse = nullptr; ///< Reverse edge (for residual graph)

    double flow;        ///< Current flow through this edge
};

/**
 * @brief Edge constructor implementation.
 */
template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double w)
    : orig(orig), dest(dest), weight(w), flow(0) {}

/**
 * @brief Returns destination vertex.
 */
template <class T>
Vertex<T> * Edge<T>::getDest() const {
    return this->dest;
}

/**
 * @brief Returns edge weight.
 */
template <class T>
double Edge<T>::getWeight() const {
    return this->weight;
}

/**
 * @brief Returns origin vertex.
 */
template <class T>
Vertex<T> * Edge<T>::getOrig() const {
    return this->orig;
}

/**
 * @brief Returns reverse edge.
 */
template <class T>
Edge<T> *Edge<T>::getReverse() const {
    return this->reverse;
}

/**
 * @brief Returns whether edge is selected.
 */
template <class T>
bool Edge<T>::isSelected() const {
    return this->selected;
}

/**
 * @brief Returns current flow.
 */
template <class T>
double Edge<T>::getFlow() const {
    return flow;
}

/**
 * @brief Sets selected flag.
 */
template <class T>
void Edge<T>::setSelected(bool selected) {
    this->selected = selected;
}

/**
 * @brief Sets edge weight.
 */
template <class T>
void Edge<T>::setWeight(double weight) {
    this->weight = weight;
}

/**
 * @brief Sets reverse edge.
 */
template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) {
    this->reverse = reverse;
}

/**
 * @brief Sets flow value.
 */
template <class T>
void Edge<T>::setFlow(double flow) {
    this->flow = flow;
}

#endif