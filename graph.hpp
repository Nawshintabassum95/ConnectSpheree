#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "structures.hpp"

// =====================================================================
// GRAPH (manual adjacency list using DynamicArray of DynamicArray)
//
// Used for:
//  - Friendship network: undirected graph, BFS used for shortest
//    "degrees of separation" path and friend recommendations
//    (BFS naturally finds nearest non-friends level by level).
//  - Community detection: DFS used to find connected components
//    (communities) - DFS is simpler/lighter for full traversal
//    since we don't need shortest-path guarantees here.
//  - Topological Sort (Kahn's algorithm, using our manual Queue):
//    models a directed graph of "notification dependency" /
//    "feature unlock order" - e.g. a user must complete profile
//    setup before friend suggestions, must have friends before
//    seeing a feed, etc. Demonstrates topological ordering of
//    prerequisite tasks for a new user's onboarding pipeline.
// =====================================================================

class Graph {
private:
    int numVertices;
    DynamicArray<DynamicArray<int>> adj; // adjacency list
    bool directed;

public:
    Graph(int n, bool isDirected = false) : numVertices(n), directed(isDirected) {
        for (int i = 0; i < n; i++) {
            DynamicArray<int> neighbors;
            adj.push_back(neighbors);
        }
    }

    int vertexCount() const { return numVertices; }

    void addEdge(int u, int v) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) return;
        adj[u].push_back(v);
        if (!directed) adj[v].push_back(u);
    }

    bool isAdjacent(int u, int v) const {
        for (int i = 0; i < adj[u].size(); i++)
            if (adj[u][i] == v) return true;
        return false;
    }

    // Remove an edge — used for unfriend
    bool removeEdge(int u, int v) {
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) return false;
        bool found = false;
        for (int i = 0; i < adj[u].size(); i++) {
            if (adj[u][i] == v) { adj[u].removeAt(i); found = true; break; }
        }
        if (!directed) {
            for (int i = 0; i < adj[v].size(); i++) {
                if (adj[v][i] == u) { adj[v].removeAt(i); break; }
            }
        }
        return found;
    }

    const DynamicArray<int>& neighbors(int u) const { return adj[u]; }

    // ---- BFS ----
    // Returns array of distances from 'source' to every vertex
    // (-1 if unreachable). Also fills 'parent' for path reconstruction.
    DynamicArray<int> bfs(int source, DynamicArray<int>* parentOut = nullptr) const {
        DynamicArray<int> dist;
        DynamicArray<bool> visited;
        DynamicArray<int> parent;
        for (int i = 0; i < numVertices; i++) {
            dist.push_back(-1);
            visited.push_back(false);
            parent.push_back(-1);
        }

        Queue<int> q;
        q.enqueue(source);
        visited[source] = true;
        dist[source] = 0;

        while (!q.empty()) {
            int u = q.front();
            q.dequeue();
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (!visited[v]) {
                    visited[v] = true;
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    q.enqueue(v);
                }
            }
        }
        if (parentOut) *parentOut = parent;
        return dist;
    }

    // Reconstruct path from BFS parent array
    DynamicArray<int> reconstructPath(const DynamicArray<int>& parent, int source, int target) const {
        DynamicArray<int> path;
        if (parent[target] == -1 && source != target) return path; // empty = no path

        int curr = target;
        Stack<int> revStack;
        while (curr != -1) {
            revStack.push(curr);
            if (curr == source) break;
            curr = parent[curr];
        }
        while (!revStack.empty()) {
            path.push_back(revStack.top());
            revStack.pop();
        }
        return path;
    }

    // ---- DFS (iterative, using manual Stack) ----
    // Used to find connected components (communities)
    void dfsVisit(int start, DynamicArray<bool>& visited, DynamicArray<int>& component) const {
        Stack<int> s;
        s.push(start);
        while (!s.empty()) {
            int u = s.top();
            s.pop();
            if (visited[u]) continue;
            visited[u] = true;
            component.push_back(u);
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (!visited[v]) s.push(v);
            }
        }
    }

    // Returns all connected components (communities)
    DynamicArray<DynamicArray<int>> findCommunities() const {
        DynamicArray<DynamicArray<int>> communities;
        DynamicArray<bool> visited;
        for (int i = 0; i < numVertices; i++) visited.push_back(false);

        for (int i = 0; i < numVertices; i++) {
            if (!visited[i]) {
                DynamicArray<int> component;
                dfsVisit(i, visited, component);
                communities.push_back(component);
            }
        }
        return communities;
    }

    // ---- TOPOLOGICAL SORT (Kahn's algorithm using manual Queue) ----
    // Only meaningful for directed graphs (e.g. onboarding task
    // dependency graph). Returns empty array if a cycle is detected.
    DynamicArray<int> topologicalSort() const {
        DynamicArray<int> inDegree;
        for (int i = 0; i < numVertices; i++) inDegree.push_back(0);

        for (int u = 0; u < numVertices; u++) {
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                inDegree[v]++;
            }
        }

        Queue<int> q;
        for (int i = 0; i < numVertices; i++) {
            if (inDegree[i] == 0) q.enqueue(i);
        }

        DynamicArray<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.dequeue();
            order.push_back(u);
            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                inDegree[v]--;
                if (inDegree[v] == 0) q.enqueue(v);
            }
        }

        if (order.size() != numVertices) {
            DynamicArray<int> empty; // cycle detected
            return empty;
        }
        return order;
    }
};

#endif // GRAPH_HPP
