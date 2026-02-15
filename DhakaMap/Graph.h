#ifndef GRAPH_H
#define GRAPH_H

#include "Utils.h"
#include <vector>
#include <string>

using namespace std;

struct Node {
    int id;
    double lat, lon;
    string name;
    
    Node(int id, double lat, double lon, string name = "") {
        this->id = id;
        this->lat = lat;
        this->lon = lon;
        this->name = name;

        if (name.empty()) {
            name = "Node" + to_string(id);
        }
    }
};

struct Edge {
    int to;
    Mode mode;
    double distance;
    
    Edge(int to, Mode mode, double distance) {
        this->to = to;
        this->mode = mode;
        this->distance = distance;
    }
};

struct Graph {
    vector<Node> nodes;
    vector<vector<Edge>> adjList;
    
    Graph() {}
    
    int findOrAddNode(double lat, double lon, string name = "");
    int findNearestNode(double lat, double lon);
    void addEdge(int from, int to, Mode mode, double distance);
};

void parseRoadmapCSV(Graph &graph, string filename);
void parseMetroCSV(Graph &graph, string filename);
void parseBusCSV(Graph &graph, string filename, Mode busMode);
void exportPathToKML(Graph &graph, vector<int> &path, string filename);

void solveProblem1(Graph &graph, double srcLat, double srcLon, double destLat, double destLon);
void solveProblem2(Graph &graph, double srcLat, double srcLon, double destLat, double destLon);
void solveProblem3(Graph &graph, double srcLat, double srcLon, double destLat, double destLon);
void solveProblem4(Graph &graph, double srcLat, double srcLon, double destLat, double destLon, int startTimeMin);
void solveProblem5(Graph &graph, double srcLat, double srcLon, double destLat, double destLon, int startTimeMin);
void solveProblem6(Graph &graph, double srcLat, double srcLon, double destLat, double destLon, int startTimeMin, int deadlineMin);

#endif