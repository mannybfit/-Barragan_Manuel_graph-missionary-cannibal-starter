#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <deque>
#include <vector>
#include <queue>
#include <algorithm>

using std::endl;
using std::cout;
using std::ostream;
using std::deque;
using std::vector;
using std::queue;

template <typename T>
class Graph;

template <typename T>
ostream& operator << (ostream& out, const Graph<T>& g);

template <typename T>
class Graph {
  friend ostream& operator << <>(ostream& out, const Graph<T>& g);

private:
  int maxVertices{100};
  vector<T> vertices;
  vector<vector<T>> adjList;

public:
  Graph();
  Graph(int maxVerticies);
  Graph(const Graph<T>& obToCopy) = delete;
  Graph& operator=(const Graph<T>& objToCopy) = delete;

  void addVertex(const T& vertex);
  void addEdge(const T& source, const T& target);
  void getPath(std::deque<T>& solution, const T& source, const T& target);

  int findVertexPos(const T& item) const;
  bool vertexExists(const T& item) const;
  int getNumVertices() const;
};

template <typename T>
Graph<T>::Graph() : maxVertices(100) {}

template <typename T>
Graph<T>::Graph(int maxVerticies) : maxVertices(maxVerticies > 0 ? maxVerticies : 0) {}

template <typename T>
void Graph<T>::addVertex(const T& vertex) {
  if (static_cast<int>(vertices.size()) >= maxVertices) {
    return;
  }
  if (findVertexPos(vertex) != -1) {
    return;
  }
  vertices.push_back(vertex);
  adjList.emplace_back();
}

template <typename T>
int Graph<T>::getNumVertices() const {
  return static_cast<int>(vertices.size());
}

template <typename T>
int Graph<T>::findVertexPos(const T& item) const {
  for (size_t i = 0; i < vertices.size(); ++i) {
    if (vertices[i] == item) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

template <typename T>
bool Graph<T>::vertexExists(const T& item) const {
  return findVertexPos(item) != -1;
}

template <typename T>
void Graph<T>::addEdge(const T& source, const T& target) {
  int srcIdx = findVertexPos(source);
  int tgtIdx = findVertexPos(target);
  if (srcIdx == -1 || tgtIdx == -1) {
    return;
  }

  const auto& neighbors = adjList[srcIdx];
  if (std::find(neighbors.begin(), neighbors.end(), target) == neighbors.end()) {
    adjList[srcIdx].push_back(target);
  }
}

template <typename T>
void Graph<T>::getPath(std::deque<T>& solution, const T& source, const T& target) {
  solution.clear();

  int startIdx = findVertexPos(source);
  int goalIdx = findVertexPos(target);
  if (startIdx == -1 || goalIdx == -1) {
    return;
  }

  if (source == target) {
    solution.push_back(source);
    return;
  }

  int n = static_cast<int>(vertices.size());
  vector<bool> visited(n, false);
  vector<int> parent(n, -1);
  queue<int> frontier;

  visited[startIdx] = true;
  parent[startIdx] = startIdx;
  frontier.push(startIdx);

  bool found = false;

  while (!frontier.empty() && !found) {
    int currIdx = frontier.front();
    frontier.pop();

    for (const T& neighborVal : adjList[currIdx]) {
      int nextIdx = findVertexPos(neighborVal);
      if (nextIdx != -1 && !visited[nextIdx]) {
        visited[nextIdx] = true;
        parent[nextIdx] = currIdx;
        frontier.push(nextIdx);

        if (nextIdx == goalIdx) {
          found = true;
          break;
        }
      }
    }
  }

  if (!found) {
    return;
  }

  int curr = goalIdx;
  while (true) {
    solution.push_front(vertices[curr]);
    if (curr == parent[curr]) {
      break;
    }
    curr = parent[curr];
  }
}

template <typename T>
ostream& operator << (ostream& out, const Graph<T>& g) {
  for (size_t i = 0; i < g.vertices.size(); ++i) {
    out << g.vertices[i] << ":";
    for (const T& edge : g.adjList[i]) {
      out << " " << edge;
    }
    out << "\n";
  }
  return out;
}

#endif
