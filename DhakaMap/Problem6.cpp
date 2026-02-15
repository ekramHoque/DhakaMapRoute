#include "Graph.h"
#include <iostream>
#include <queue>
#include <cmath>

using namespace std;

void solveProblem6(Graph &graph, double srcLat, double srcLon, 
                   double destLat, double destLon, int startTimeMin, int deadlineMin) {
    
    cout << "\n=== Problem 6: Cheapest with Deadline ===\n";
    
    int source = graph.findNearestNode(srcLat, srcLon);
    int target = graph.findNearestNode(destLat, destLon);
    
    if (source == -1 || target == -1) {
        cout << "Error: Could not find nodes\n";
        return;
    }
    
    cout << "Source Node: " << graph.nodes[source].name << "\n";
    cout << "Target Node: " << graph.nodes[target].name << "\n";
    cout << "Start Time: " << formatTime(startTimeMin) << "\n";
    cout << "Deadline: " << formatTime(deadlineMin) << "\n";
    
    if (deadlineMin <= startTimeMin) {
        cout << "Error: Deadline must be after start time\n";
        return;
    }
    
    int n = graph.nodes.size();
    
    double carRate = 20.0;
    double metroRate = 5.0;
    double bikolpoRate = 7.0;
    double uttaraRate = 10.0;
    
    vector<double> cost(n, INF);
    vector<double> arrivalTime(n, INF);
    vector<int> prev(n, -1);
    vector<int> prevEdgeIdx(n, -1);
    vector<bool> visited(n, false);
    
    cost[source] = 0;
    arrivalTime[source] = startTimeMin;
    
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    pq.push({0, source});
    
    while (!pq.empty()) {
        auto [currentCost, u] = pq.top();
        pq.pop();
        
        if (visited[u]) continue;
        visited[u] = true;
        
        if (u == target) break;
        
        Mode arrivalMode = MODE_CAR;
        if (prevEdgeIdx[u] >= 0) {
            arrivalMode = graph.adjList[prev[u]][prevEdgeIdx[u]].mode;
        }
        
        for (int edgeIdx = 0; edgeIdx < graph.adjList[u].size(); edgeIdx++) {
            auto &edge = graph.adjList[u][edgeIdx];
            
            if (edge.mode != MODE_CAR && edge.mode != MODE_METRO && 
                edge.mode != MODE_BIKOLPO && edge.mode != MODE_UTTARA) {
                continue;
            }
            
            int v = edge.to;
            
            double waitTime = 0.0;
            if (edge.mode != MODE_CAR && edge.mode != MODE_WALK) {
                if (edge.mode != arrivalMode || u == source) {
                    waitTime = getWaitingTimeProblem6((int)arrivalTime[u], edge.mode);
                    if (waitTime >= INF) continue;
                }
            }
            
            double speed = CAR_SPEED_PROBLEM6_KMH;
            if (edge.mode == MODE_METRO) speed = METRO_SPEED_PROBLEM6_KMH;
            else if (edge.mode == MODE_BIKOLPO) speed = BIKOLPO_SPEED_PROBLEM6_KMH;
            else if (edge.mode == MODE_UTTARA) speed = UTTARA_SPEED_PROBLEM6_KMH;
            
            double travelTime = (edge.distance / speed) * 60.0;
            double newArrivalTime = arrivalTime[u] + waitTime + travelTime;
            
            if (newArrivalTime > deadlineMin) {
                continue;
            }
            
            double rate = carRate;
            if (edge.mode == MODE_METRO) rate = metroRate;
            else if (edge.mode == MODE_BIKOLPO) rate = bikolpoRate;
            else if (edge.mode == MODE_UTTARA) rate = uttaraRate;
            
            double edgeCost = edge.distance * rate;
            double newCost = cost[u] + edgeCost;
            
            if (newCost < cost[v]) {
                cost[v] = newCost;
                arrivalTime[v] = newArrivalTime;
                prev[v] = u;
                prevEdgeIdx[v] = edgeIdx;
                pq.push({newCost, v});
            }
        }
    }
    
    if (cost[target] >= INF) {
        cout << "No path found that meets the deadline!\n";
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
    cout << "Arrival Time: " << formatTime((int)arrivalTime[target]) << "\n";
    
    double slack = deadlineMin - arrivalTime[target];
    if (slack >= 0) {
        cout << "Status: ON TIME (" << slack << " minutes early)\n";
    } else {
        cout << "Status: LATE (" << (-slack) << " minutes late)\n";
    }
    
    double currentTime = startTimeMin;
    double totalDistance = 0.0;
    double totalCost = 0.0;
    double totalTravelTime = 0.0;
    
    cout << "\nProblem No: 6\n";
    cout << "Source: (" << srcLon << ", " << srcLat << ")\n";
    cout << "Destination: (" << destLon << ", " << destLat << ")\n";
    cout << "Start Time: " << formatTime(startTimeMin) << "\n";
    cout << "Deadline: " << formatTime(deadlineMin) << "\n\n";
    
    if (fabs(graph.nodes[source].lat - srcLat) > 1e-6 || 
        fabs(graph.nodes[source].lon - srcLon) > 1e-6) {
        double walkDist = haversineDistance(srcLat, srcLon, 
                                           graph.nodes[source].lat, 
                                           graph.nodes[source].lon);
        double walkTime = (walkDist / WALK_SPEED_KMH) * 60.0;
        
        cout << "[" << formatTime((int)currentTime) << "] Walk from Source to "
             << graph.nodes[source].name << ", Distance: " << walkDist 
             << " km, Time: " << walkTime << " min, Cost: ৳0.00\n";
        
        totalDistance += walkDist;
        totalTravelTime += walkTime;
        currentTime += walkTime;
    }
    
    Mode prevMode = MODE_CAR;
    bool isFirstSegment = true;
    
    for (int i = path.size() - 1; i > 0; i--) {
        int from = path[i];
        int to = path[i - 1];
        int edgeIdx = edgePath[i - 1];
        
        auto &edge = graph.adjList[from][edgeIdx];
        double segDist = edge.distance;
        Mode mode = edge.mode;
        
        if (mode != MODE_CAR && mode != MODE_WALK) {
            if (isFirstSegment || mode != prevMode) {
                double waitTime = getWaitingTimeProblem6((int)currentTime, mode);
                if (waitTime > 0 && waitTime < INF) {
                    cout << "[" << formatTime((int)currentTime) << "] Wait for "
                         << getModeName(mode) << ": " << waitTime << " minutes\n";
                    currentTime += waitTime;
                    totalTravelTime += waitTime;
                }
            }
        }
        
        double speed = CAR_SPEED_PROBLEM6_KMH;
        if (mode == MODE_METRO) speed = METRO_SPEED_PROBLEM6_KMH;
        else if (mode == MODE_BIKOLPO) speed = BIKOLPO_SPEED_PROBLEM6_KMH;
        else if (mode == MODE_UTTARA) speed = UTTARA_SPEED_PROBLEM6_KMH;
        
        double rate = carRate;
        if (mode == MODE_METRO) rate = metroRate;
        else if (mode == MODE_BIKOLPO) rate = bikolpoRate;
        else if (mode == MODE_UTTARA) rate = uttaraRate;
        
        double segCost = segDist * rate;
        double travelTime = (segDist / speed) * 60.0;
        
        totalDistance += segDist;
        totalCost += segCost;
        totalTravelTime += travelTime;
        
        cout << "[" << formatTime((int)currentTime) << "] Ride " << getModeName(mode)
             << " from " << graph.nodes[from].name << " to " << graph.nodes[to].name
             << ", Distance: " << segDist << " km, Time: " << travelTime 
             << " min, Cost: ৳" << segCost << "\n";
        
        currentTime += travelTime;
        prevMode = mode;
        isFirstSegment = false;
    }
    
    if (fabs(graph.nodes[target].lat - destLat) > 1e-6 || 
        fabs(graph.nodes[target].lon - destLon) > 1e-6) {
        double walkDist = haversineDistance(graph.nodes[target].lat, 
                                           graph.nodes[target].lon,
                                           destLat, destLon);
        double walkTime = (walkDist / WALK_SPEED_KMH) * 60.0;
        
        cout << "[" << formatTime((int)currentTime) << "] Walk from "
             << graph.nodes[target].name << " to Destination, Distance: " 
             << walkDist << " km, Time: " << walkTime << " min, Cost: ৳0.00\n";
        
        totalDistance += walkDist;
        totalTravelTime += walkTime;
        currentTime += walkTime;
    }
    
    cout << "\nArrival Time: " << formatTime((int)currentTime) << "\n";
    cout << "Total Distance: " << totalDistance << " km\n";
    cout << "Total Travel Time: " << totalTravelTime << " minutes (" 
         << (totalTravelTime / 60.0) << " hours)\n";
    cout << "Total Cost: ৳" << totalCost << "\n";
    
    exportPathToKML(graph, path, "route_problem6.kml");
}