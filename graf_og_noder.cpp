#include <iostream>
#include <vector>
#include <list>

class Kant {
public:
    int NodeID;
    Kant(int nodeID) : NodeID(nodeID) {}
    int getNodeID() const { return NodeID; }
};

class Node {
public:
    int node_id;
    std::list<Kant> Kaliste;

    Node(int id = 0) : node_id(id) {}

    int getNodeID() const { return node_id; }

    void printKliste() const {
        for (const auto &Kv : Kaliste) {
            std::cout << Kv.getNodeID() << " --> ";
        }
        std::cout << "NULL\n";
    }
};

class Graph {
    std::vector<Node> noder;

public:
    bool checkNodefinnes(int noid) const {
        for (const auto &n : noder) {
            if (n.getNodeID() == noid) return true;
        }
        return false;
    }

    void LeggtilNode(Node nyNode) {
        if (checkNodefinnes(nyNode.getNodeID())) {
            std::cout << "Duplikat node ikke lagt til\n";
        } else {
            noder.push_back(nyNode);
        }
    }

    void LeggtilKanter(int fraNode, int tilNode) {
        if (checkNodefinnes(fraNode) && checkNodefinnes(tilNode)) {
            for (auto &n : noder) {
                if (n.getNodeID() == fraNode) {
                    n.Kaliste.push_back(Kant(tilNode));
                }
            }
        } else {
            std::cout << "Kan ikke lage kanter mellom noder som ikke finnes\n";
        }
    }

    void SlettKanter(int fraNode, int tilNode) {
        for (auto &n : noder) {
            if (n.getNodeID() == fraNode || n.getNodeID() == tilNode) {
                for (auto kt = n.Kaliste.begin(); kt != n.Kaliste.end(); ) {
                    if (kt->getNodeID() == (n.getNodeID() == fraNode ? tilNode : fraNode)) {
                        kt = n.Kaliste.erase(kt);
                    } else {
                        ++kt;
                    }
                }
            }
        }
        std::cout << "Kant mellom " << fraNode << " og " << tilNode << " slettet\n";
    }

    void SlettNode(int nod) {
        // Fjern alle kanter til noden
        for (auto &n : noder) {
            for (auto kt = n.Kaliste.begin(); kt != n.Kaliste.end(); ) {
                if (kt->getNodeID() == nod) kt = n.Kaliste.erase(kt);
                else ++kt;
            }
        }

        // Fjern noden selv
        for (auto it = noder.begin(); it != noder.end(); ++it) {
            if (it->getNodeID() == nod) {
                noder.erase(it);
                break;
            }
        }
        std::cout << "Node " << nod << " slettet\n";
    }

    void printGraph() const {
        for (const auto &n : noder) {
            std::cout << "(" << n.getNodeID() << ") --> ";
            n.printKliste();
        }
    }
};

int main() {
    Graph Newgraph;

    std::cout << "Nye noder og kanter lagt til\n";

    // Legg til noder
    Newgraph.LeggtilNode(Node(1));
    Newgraph.LeggtilNode(Node(2));
    Newgraph.LeggtilNode(Node(3));
    Newgraph.LeggtilNode(Node(4));

    // Legg til kanter
    Newgraph.LeggtilKanter(1, 2);
    Newgraph.LeggtilKanter(1, 3);
    Newgraph.LeggtilKanter(2, 3);
    Newgraph.LeggtilKanter(3, 4);
    Newgraph.LeggtilKanter(4, 3);

    Newgraph.printGraph();
    std::cout << "________________________\n";

    // Slett node 1
    Newgraph.SlettNode(1);
    Newgraph.printGraph();
    std::cout << "__________________________\n";

    // Slett kant mellom 2 og 3
    Newgraph.SlettKanter(2, 3);
    Newgraph.printGraph();

    return 0;
}