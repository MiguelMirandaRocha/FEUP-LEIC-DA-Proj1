#ifndef VERTEX_H
#define VERTEX_H

#include <vector>
#include "Edge.h"
#include "MutablePriorityQueue.h"

/**
 * @brief Represents a vertex in the graph.
 *
 * A vertex stores:
 * - its information
 * - outgoing edges
 * - incoming edges
 *
 * It also has auxiliary fields that are useful in graph algorithms.
 */
template <class T>
class Vertex {
public:
    /**
     * @brief Constructs a vertex with the given information.
     *
     * @param in Information stored in the vertex.
     */
    Vertex(T in);

    bool operator<(Vertex<T> & vertex) const; // required by MutablePriorityQueue

    /// @brief Returns the information stored in the vertex.
    T getInfo() const;

    /// @brief Returns the list of outgoing edges.
    std::vector<Edge<T> *> getAdj() const;

    /// @brief Returns whether the vertex was visited.
    bool isVisited() const;

    /// @brief Returns whether the vertex is being processed.
    bool isProcessing() const;

    /// @brief Returns the indegree of the vertex.
    unsigned int getIndegree() const;

    /// @brief Returns the current distance value.
    double getDist() const;

    /// @brief Returns the edge used to reach this vertex in a path.
    Edge<T> *getPath() const;

    /// @brief Returns the list of incoming edges.
    std::vector<Edge<T> *> getIncoming() const;

    /// @brief Sets the information stored in the vertex.
    void setInfo(T info);

    /// @brief Sets visited flag.
    void setVisited(bool visited);

    /// @brief Sets processing flag.
    void setProcessing(bool processing);

    /// @brief Returns the low value (used in some graph algorithms).
    int getLow() const;

    /// @brief Sets the low value.
    void setLow(int value);

    /// @brief Returns the num value (used in some graph algorithms).
    int getNum() const;

    /// @brief Sets the num value.
    void setNum(int value);

    /// @brief Sets indegree.
    void setIndegree(unsigned int indegree);

    /// @brief Sets distance value.
    void setDist(double dist);

    /// @brief Sets path edge.
    void setPath(Edge<T> *path);

    /*
     * Auxiliary function to add an outgoing edge to a vertex (this),
     * with a given destination vertex (d) and edge weight (w).
     */
    Edge<T> * addEdge(Vertex<T> *dest, double w);

    /*
     * Auxiliary function to remove an outgoing edge (with a given destination (d))
     * from a vertex (this).
     * Returns true if successful, and false if such edge does not exist.
     */
    bool removeEdge(T in);

    /*
     * Auxiliary function to remove an outgoing edge of a vertex.
     */
    void removeOutgoingEdges();

    friend class MutablePriorityQueue<Vertex>;

protected:
    T info; ///< Vertex information
    std::vector<Edge<T> *> adj;  ///< Outgoing edges

    // auxiliary fields
    bool visited = false;      ///< Used by DFS, BFS, etc.
    bool processing = false;   ///< Used by some graph algorithms
    int low = -1, num = -1;    ///< Used by SCC / Tarjan-like algorithms
    unsigned int indegree;     ///< Used by topological sort
    double dist = 0;           ///< Distance value
    Edge<T> *path = nullptr;   ///< Previous edge in a path

    std::vector<Edge<T> *> incoming; ///< Incoming edges

    int queueIndex = 0; ///< Used by MutablePriorityQueue

    /**
     * @brief Deletes an edge and removes it from the destination incoming list.
     *
     * @param edge Edge to delete.
     */
    void deleteEdge(Edge<T> *edge);
};

/**
 * @brief Vertex constructor implementation.
 */
template <class T>
Vertex<T>::Vertex(T in): info(in) {}

/*
 * Auxiliary function to add an outgoing edge to a vertex (this),
 * with a given destination vertex (d) and edge weight (w).
 */
template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, double w) {
    auto newEdge = new Edge<T>(this, d, w);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

/*
 * Auxiliary function to remove an outgoing edge (with a given destination (d))
 * from a vertex (this).
 * Returns true if successful, and false if such edge does not exist.
 */
template <class T>
bool Vertex<T>::removeEdge(T in) {
    bool removedEdge = false;
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        Vertex<T> *dest = edge->getDest();
        if (dest->getInfo() == in) {
            it = adj.erase(it);
            deleteEdge(edge);
            removedEdge = true; // allows for multiple edges to connect the same pair of vertices (multigraph)
        }
        else {
            it++;
        }
    }
    return removedEdge;
}

/*
 * Auxiliary function to remove an outgoing edge of a vertex.
 */
template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}

/**
 * @brief Comparison operator used by MutablePriorityQueue.
 */
template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->dist < vertex.dist;
}

/**
 * @brief Returns the information stored in the vertex.
 */
template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

/**
 * @brief Returns the low value.
 */
template <class T>
int Vertex<T>::getLow() const {
    return this->low;
}

/**
 * @brief Sets the low value.
 */
template <class T>
void Vertex<T>::setLow(int value) {
    this->low = value;
}

/**
 * @brief Returns the num value.
 */
template <class T>
int Vertex<T>::getNum() const {
    return this->num;
}

/**
 * @brief Sets the num value.
 */
template <class T>
void Vertex<T>::setNum(int value) {
    this->num = value;
}

/**
 * @brief Returns outgoing edges.
 */
template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}

/**
 * @brief Returns visited flag.
 */
template <class T>
bool Vertex<T>::isVisited() const {
    return this->visited;
}

/**
 * @brief Returns processing flag.
 */
template <class T>
bool Vertex<T>::isProcessing() const {
    return this->processing;
}

/**
 * @brief Returns indegree.
 */
template <class T>
unsigned int Vertex<T>::getIndegree() const {
    return this->indegree;
}

/**
 * @brief Returns distance value.
 */
template <class T>
double Vertex<T>::getDist() const {
    return this->dist;
}

/**
 * @brief Returns path edge.
 */
template <class T>
Edge<T> *Vertex<T>::getPath() const {
    return this->path;
}

/**
 * @brief Returns incoming edges.
 */
template <class T>
std::vector<Edge<T> *> Vertex<T>::getIncoming() const {
    return this->incoming;
}

/**
 * @brief Sets vertex information.
 */
template <class T>
void Vertex<T>::setInfo(T in) {
    this->info = in;
}

/**
 * @brief Sets visited flag.
 */
template <class T>
void Vertex<T>::setVisited(bool visited) {
    this->visited = visited;
}

/**
 * @brief Sets processing flag.
 */
template <class T>
void Vertex<T>::setProcessing(bool processing) {
    this->processing = processing;
}

/**
 * @brief Sets indegree.
 */
template <class T>
void Vertex<T>::setIndegree(unsigned int indegree) {
    this->indegree = indegree;
}

/**
 * @brief Sets distance value.
 */
template <class T>
void Vertex<T>::setDist(double dist) {
    this->dist = dist;
}

/**
 * @brief Sets path edge.
 */
template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    this->path = path;
}

/**
 * @brief Deletes an edge and removes it from the destination incoming list.
 */
template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge) {
    Vertex<T> *dest = edge->getDest();
    // Remove the corresponding edge from the incoming list
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end()) {
        if ((*it)->getOrig()->getInfo() == info) {
            it = dest->incoming.erase(it);
        }
        else {
            it++;
        }
    }
    delete edge;
}

#endif