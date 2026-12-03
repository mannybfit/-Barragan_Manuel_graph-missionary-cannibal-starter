#ifndef MC_H
#define MC_H

#include "GameState.h"
#include <deque>
using std::deque;

class MC {
public:
    MC();
    MC(const GameState&);
    void buildGraph(const GameState&);
    void solve();
    void getGraphPath(deque<GameState>& solution, const GameState& src, const GameState& target);
private:
    Graph<GameState> graph;
};

MC::MC() {
    GameState start(3, 3, true);
    graph.addVertex(start);
    buildGraph(start);
}

void MC::getGraphPath(deque<GameState>& solution, const GameState& src, const GameState& target) {
    graph.getPath(solution, src, target);
}

MC::MC(const GameState& start) {
    graph.addVertex(start);
    buildGraph(start);
}

void MC::buildGraph(const GameState& curr) {
    if (!curr.isValidState()) {
        return;
    }

    bool boatSide = !curr.isBoatLeft();

    for (int m = 0; m <= 2; m++) {
        for (int c = 0; c <= 2; c++) {
            if (m + c > 2 || m + c == 0) continue;

            int missToMove, cansToMove;
            if (curr.isBoatLeft()) {
                missToMove = curr.getMissionariesLeft() - m;
                cansToMove = curr.getCannibalsLeft() - c;
            } else {
                missToMove = curr.getMissionariesLeft() + m;
                cansToMove = curr.getCannibalsLeft() + c;
            }

            GameState state(missToMove, cansToMove, boatSide);

            if (state.isValidState()) {
                bool alreadyVisited = graph.vertexExists(state);
                if (!alreadyVisited) {
                    graph.addVertex(state);
                }
                graph.addEdge(curr, state);
                graph.addEdge(state, curr);

                if (!alreadyVisited) {
                    buildGraph(state);
                }
            }
        }
    }
}

#endif