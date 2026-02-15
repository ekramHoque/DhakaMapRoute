#include "Graph.h"
#include <iostream>
#include <queue>
#include <cmath>

using namespace std;

void solveProblem1(Graph &transportNetwork, double sourceLatitude, double sourceLongitude, 
                   double destinationLatitude, double destinationLongitude) {
    cout << "\n=== Problem 1: Shortest Car Route ===\n";
    
    int sourceNodeId = transportNetwork.findNearestNode(sourceLatitude, sourceLongitude);
    int targetNodeId = transportNetwork.findNearestNode(destinationLatitude, destinationLongitude);
    
    if (sourceNodeId == -1 || targetNodeId == -1) {
        cout << "Error: Could not find nodes\n";
        return;
    }
    
    cout << "Source Node: " << transportNetwork.nodes[sourceNodeId].name 
         << " (" << transportNetwork.nodes[sourceNodeId].lat << ", " << transportNetwork.nodes[sourceNodeId].lon << ")\n";
    cout << "Target Node: " << transportNetwork.nodes[targetNodeId].name 
         << " (" << transportNetwork.nodes[targetNodeId].lat << ", " << transportNetwork.nodes[targetNodeId].lon << ")\n";
    
    int totalNodeCount = transportNetwork.nodes.size();
    
    vector<double> distanceFromSource(totalNodeCount, INF);
    vector<int> previousNode(totalNodeCount, -1);
    vector<bool> isVisited(totalNodeCount, false);
    
    distanceFromSource[sourceNodeId] = 0;
 
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> priorityQueue;
    priorityQueue.push({0, sourceNodeId});

    while (!priorityQueue.empty()) {
        auto [currentDistance, currentNode] = priorityQueue.top();
        priorityQueue.pop();
        
        if (isVisited[currentNode]) continue;
        isVisited[currentNode] = true;
        
        if (currentNode == targetNodeId) break;
        
        for (auto &adjacentEdge : transportNetwork.adjList[currentNode]) {
            if (adjacentEdge.mode != MODE_CAR) continue;
            
            int neighborNode = adjacentEdge.to;
            double newDistance = distanceFromSource[currentNode] + adjacentEdge.distance;
            
            if (newDistance < distanceFromSource[neighborNode]) {
                distanceFromSource[neighborNode] = newDistance;
                previousNode[neighborNode] = currentNode;
                priorityQueue.push({newDistance, neighborNode});
            }
        }
    }
    
    if (distanceFromSource[targetNodeId] >= INF) {
        cout << "No path found!\n";
        return;
    }
    
    vector<int> routePath;
    for (int currentNode = targetNodeId; currentNode != -1; currentNode = previousNode[currentNode]) {
        routePath.push_back(currentNode);
    }
    
    cout << "\n--- Route Details ---\n";
    cout << "Total Distance: " << distanceFromSource[targetNodeId] << " km\n";
    
    double carCostPerKm = 20.0;
    double totalRouteCost = 0.0;
    double totalRouteDistance = 0.0;
    
    cout << "\nProblem No: 1\n";
    cout << "Source: (" << sourceLongitude << ", " << sourceLatitude << ")\n";
    cout << "Destination: (" << destinationLongitude << ", " << destinationLatitude << ")\n\n";
    
    if (fabs(transportNetwork.nodes[sourceNodeId].lat - sourceLatitude) > 1e-6 ||
        fabs(transportNetwork.nodes[sourceNodeId].lon - sourceLongitude) > 1e-6) {
        double walkingDistance = haversineDistance(sourceLatitude, sourceLongitude, 
                                           transportNetwork.nodes[sourceNodeId].lat, 
                                           transportNetwork.nodes[sourceNodeId].lon);
        cout << "Walk from Source (" << sourceLongitude << ", " << sourceLatitude << ") to "
             << transportNetwork.nodes[sourceNodeId].name << " (" << transportNetwork.nodes[sourceNodeId].lon 
             << ", " << transportNetwork.nodes[sourceNodeId].lat << "), Distance: " << walkingDistance 
             << " km, Cost: ৳0.00\n";
        totalRouteDistance += walkingDistance;
    }
    
    for (int pathIndex = routePath.size() - 1; pathIndex > 0; pathIndex--) {
        int fromNodeId = routePath[pathIndex];
        int toNodeId = routePath[pathIndex - 1];
        
        double segmentDistance = 0;
        for (auto &adjacentEdge : transportNetwork.adjList[fromNodeId]) {
            if (adjacentEdge.to == toNodeId && adjacentEdge.mode == MODE_CAR) {
                segmentDistance = adjacentEdge.distance;
                break;
            }
        }
        
        double segmentCost = segmentDistance * carCostPerKm;
        totalRouteDistance += segmentDistance;
        totalRouteCost += segmentCost;
        
        cout << "Ride Car from " << transportNetwork.nodes[fromNodeId].name 
             << " (" << transportNetwork.nodes[fromNodeId].lon << ", " << transportNetwork.nodes[fromNodeId].lat << ") to "
             << transportNetwork.nodes[toNodeId].name << " (" << transportNetwork.nodes[toNodeId].lon << ", " 
             << transportNetwork.nodes[toNodeId].lat << "), Distance: " << segmentDistance 
             << " km, Cost: ৳" << segmentCost << "\n";
    }
    
    cout << "\nTotal Distance: " << totalRouteDistance << " km\n";
    cout << "Total Cost: ৳" << totalRouteCost << "\n";
    
    exportPathToKML(transportNetwork, routePath, "route_problem1.kml");
}
