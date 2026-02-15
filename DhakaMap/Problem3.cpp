#include "Graph.h"
#include <iostream>
#include <queue>
#include <cmath>

using namespace std;

void solveProblem3(Graph &graph, double srcLat, double srcLon, 
                   double destLat, double destLon) {
    
    cout << "\n=== Problem 3: Cheapest Route (All Modes) ===\n";
    
    int source = graph.findNearestNode(srcLat, srcLon);
    int target = graph.findNearestNode(destLat, destLon);
    
    if (source == -1 || target == -1) {
        cout << "Error: Could not find nodes\n";
        return;
    }
    
    cout << "Source Node: " << graph.nodes[source].name << "\n";
    cout << "Target Node: " << graph.nodes[target].name << "\n";
    
    int n = graph.nodes.size();
    
    double carRate = 20.0;
    double metroRate = 5.0;
    double bikolpoRate = 7.0;
    double uttaraRate = 10.0;
    
    vector<double> cost(n, INF);
    vector<int> prev(n, -1);
    vector<int> prevEdgeIdx(n, -1);
    vector<bool> visited(n, false);
    
    cost[source] = 0;
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    pq.push({0, source});
    
    while (!pq.empty()) {
        auto [currentCost, u] = pq.top();
        pq.pop();
        
        if (visited[u]) continue;
        visited[u] = true;
        
        if (u == target) break;
        
        for (int edgeIdx = 0; edgeIdx < graph.adjList[u].size(); edgeIdx++) {
            auto &edge = graph.adjList[u][edgeIdx];
            
            if (edge.mode != MODE_CAR && edge.mode != MODE_METRO && 
                edge.mode != MODE_BIKOLPO && edge.mode != MODE_UTTARA) {
                continue;
            }
            
            int v = edge.to;
            
            double rate = carRate;
            if (edge.mode == MODE_METRO) rate = metroRate;
            else if (edge.mode == MODE_BIKOLPO) rate = bikolpoRate;
            else if (edge.mode == MODE_UTTARA) rate = uttaraRate;
            
            double edgeCost = edge.distance * rate;
            double newCost = cost[u] + edgeCost;
            
            if (newCost < cost[v]) {
                cost[v] = newCost;
                prev[v] = u;
                prevEdgeIdx[v] = edgeIdx;
                pq.push({newCost, v});
            }
        }
    }
    
    if (cost[target] >= INF) {
        cout << "No path found!\n";
        return;
    }
    
    vector<int> path;
    vector<int> edgePath;
    for (int at = target; at != -1; at = prev[at]) {
        path.push_back(at);
        edgePath.push_back(prevEdgeIdx[at]);
    }
    
    cout << "\n--- Route Details ---\n";
    cout << "Total Cost: ৳" << cost[target] << "\n";
    
    double totalDistance = 0.0;
    double totalCost = 0.0;
    
    cout << "\nProblem No: 3\n";
    cout << "Source: (" << srcLon << ", " << srcLat << ")\n";
    cout << "Destination: (" << destLon << ", " << destLat << ")\n\n";
    
    if (fabs(graph.nodes[source].lat - srcLat) > 1e-6 || 
        fabs(graph.nodes[source].lon - srcLon) > 1e-6) {
        double walkDist = haversineDistance(srcLat, srcLon, 
                                           graph.nodes[source].lat, 
                                           graph.nodes[source].lon);
        cout << "Walk from Source to " << graph.nodes[source].name 
             << ", Distance: " << walkDist << " km, Cost: ৳0.00\n";
        totalDistance += walkDist;
    }
    
    for (int i = path.size() - 1; i > 0; i--) {
        int from = path[i];
        int to = path[i - 1];
        int edgeIdx = edgePath[i - 1];
        
        auto &edge = graph.adjList[from][edgeIdx];
        double segDist = edge.distance;
        Mode mode = edge.mode;
        
        double rate = carRate;
        if (mode == MODE_METRO) rate = metroRate;
        else if (mode == MODE_BIKOLPO) rate = bikolpoRate;
        else if (mode == MODE_UTTARA) rate = uttaraRate;
        
        double segCost = segDist * rate;
        totalDistance += segDist;
        totalCost += segCost;
        
        cout << "Ride " << getModeName(mode) << " from " << graph.nodes[from].name 
             << " to " << graph.nodes[to].name << ", Distance: " << segDist 
             << " km, Cost: ৳" << segCost << "\n";
    }
    
    if (fabs(graph.nodes[target].lat - destLat) > 1e-6 || 
        fabs(graph.nodes[target].lon - destLon) > 1e-6) {
        double walkDist = haversineDistance(graph.nodes[target].lat, 
                                           graph.nodes[target].lon,
                                           destLat, destLon);
        cout << "Walk from " << graph.nodes[target].name 
             << " to Destination, Distance: " << walkDist << " km, Cost: ৳0.00\n";
        totalDistance += walkDist;
    }
    
    cout << "\nTotal Distance: " << totalDistance << " km\n";
    cout << "Total Cost: ৳" << totalCost << "\n";
    
    exportPathToKML(graph, path, "route_problem3.kml");
}
