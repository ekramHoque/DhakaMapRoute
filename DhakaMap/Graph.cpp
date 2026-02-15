#include "Graph.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <queue>
#include <limits>

using namespace std;

int Graph::findOrAddNode(double latitude, double longitude, string nodeName) {
    double coordinateTolerance = 0.0001;
    
    for (int nodeIndex = 0; nodeIndex < nodes.size(); nodeIndex++) {
        if (fabs(nodes[nodeIndex].lat - latitude) < coordinateTolerance &&
            fabs(nodes[nodeIndex].lon - longitude) < coordinateTolerance) {
            if (!nodeName.empty() && nodes[nodeIndex].name.find("Node") == 0) {
                nodes[nodeIndex].name = nodeName;
            } else if (!nodeName.empty() && nodeName.find("Node") != 0) {
                nodes[nodeIndex].name = nodeName;
            }
            return nodeIndex;
        }
    }
    
    int newNodeId = nodes.size();
    if (nodeName.empty()) {
        nodeName = "Node" + to_string(newNodeId);
    }
    nodes.push_back(Node(newNodeId, latitude, longitude, nodeName));
    
    adjList.push_back(vector<Edge>());
    
    return newNodeId;
}

int Graph::findNearestNode(double latitude, double longitude) {
    if (nodes.empty()) return -1;
    
    int closestNodeId = -1;
    double minimumDistance = INF;
    
    for (int nodeIndex = 0; nodeIndex < nodes.size(); nodeIndex++) {
        double currentDistance = haversineDistance(latitude, longitude, nodes[nodeIndex].lat, nodes[nodeIndex].lon);
        if (currentDistance < minimumDistance) {
            minimumDistance = currentDistance;
            closestNodeId = nodeIndex;
        }
    }
    
    return closestNodeId;
}

void Graph::addEdge(int sourceNode, int destinationNode, Mode transportMode, double edgeDistance) {
    for (auto &existingEdge : adjList[sourceNode]) {
        if (existingEdge.to == destinationNode && existingEdge.mode == transportMode) {
            if (edgeDistance < existingEdge.distance) {
                existingEdge.distance = edgeDistance;
            }
            return;
        }
    }
    adjList[sourceNode].push_back(Edge(destinationNode, transportMode, edgeDistance));
}

void parseRoadmapCSV(Graph &transportNetwork, string csvFilename) {
    ifstream inputFile(csvFilename);
    if (!inputFile.is_open()) {
        cout << "Error: Could not open " << csvFilename << endl;
        return;
    }
    
    string currentLine;
    int roadSegmentCount = 0;
    
    while (getline(inputFile, currentLine)) {
        if (currentLine.empty()) continue;

        vector<string> csvTokens = splitCSV(currentLine);
        
        if (csvTokens.size() < 6) continue;
        
        string altitudeToken = csvTokens[csvTokens.size() - 2];
        string lengthToken = csvTokens[csvTokens.size() - 1];
        
        if (!isNumber(altitudeToken) || !isNumber(lengthToken)) continue;
        
        int coordinateCount = csvTokens.size() - 3;
        if (coordinateCount < 4 || coordinateCount % 2 != 0) continue;
        
        roadSegmentCount++;
        
        for (int tokenIndex = 1; tokenIndex + 3 <= csvTokens.size() - 2; tokenIndex += 2) {
            double longitude1 = stod(csvTokens[tokenIndex]);
            double latitude1 = stod(csvTokens[tokenIndex + 1]);
            double longitude2 = stod(csvTokens[tokenIndex + 2]);
            double latitude2 = stod(csvTokens[tokenIndex + 3]);
            
            int fromNodeId = transportNetwork.findOrAddNode(latitude1, longitude1);
            int toNodeId = transportNetwork.findOrAddNode(latitude2, longitude2);
            
            double segmentDistance = haversineDistance(latitude1, longitude1, latitude2, longitude2);
            
            transportNetwork.addEdge(fromNodeId, toNodeId, MODE_CAR, segmentDistance);
            transportNetwork.addEdge(toNodeId, fromNodeId, MODE_CAR, segmentDistance);
        }
    }
    
    inputFile.close();
    cout << "Parsed " << roadSegmentCount << " road segments from " << csvFilename << endl;
}

void parseMetroCSV(Graph &transportNetwork, string csvFilename) {
    ifstream inputFile(csvFilename);
    if (!inputFile.is_open()) {
        cout << "Error: Could not open " << csvFilename << endl;
        return;
    }
    
    string currentLine;
    int metroRouteCount = 0;
    
    while (getline(inputFile, currentLine)) {
        if (currentLine.empty()) continue;
        
        vector<string> csvTokens = splitCSV(currentLine);
        
        if (csvTokens.size() < 5) continue;
        
        string startStationName = csvTokens[csvTokens.size() - 2];
        string endStationName = csvTokens[csvTokens.size() - 1];
        trim(startStationName);
        trim(endStationName);
        
        string normalizedStartStation = normalizeStationName(startStationName);
        string normalizedEndStation = normalizeStationName(endStationName);
        
        if (isNumber(normalizedStartStation) || isNumber(normalizedEndStation)) continue;
        
        int coordinateCount = csvTokens.size() - 3;
        if (coordinateCount < 4 || coordinateCount % 2 != 0) continue;
        
        metroRouteCount++;
        
        double startLongitude = stod(csvTokens[1]);
        double startLatitude = stod(csvTokens[2]);
        
        int lastCoordinateIndex = csvTokens.size() - 3;
        double endLongitude = stod(csvTokens[lastCoordinateIndex - 1]);
        double endLatitude = stod(csvTokens[lastCoordinateIndex]);
        
        int startNodeId = transportNetwork.findOrAddNode(startLatitude, startLongitude, startStationName);
        int endNodeId = transportNetwork.findOrAddNode(endLatitude, endLongitude, endStationName);
        
        double totalRouteDistance = 0.0;
        for (int tokenIndex = 1; tokenIndex + 3 <= csvTokens.size() - 2; tokenIndex += 2) {
            double longitude1 = stod(csvTokens[tokenIndex]);
            double latitude1 = stod(csvTokens[tokenIndex + 1]);
            double longitude2 = stod(csvTokens[tokenIndex + 2]);
            double latitude2 = stod(csvTokens[tokenIndex + 3]);
            
            totalRouteDistance += haversineDistance(latitude1, longitude1, latitude2, longitude2);
        }
        
        transportNetwork.addEdge(startNodeId, endNodeId, MODE_METRO, totalRouteDistance);
    }
    
    inputFile.close();
    cout << "Parsed " << metroRouteCount << " metro routes from " << csvFilename << endl;
}

void parseBusCSV(Graph &transportNetwork, string csvFilename, Mode busTransportMode) {
    ifstream inputFile(csvFilename);
    if (!inputFile.is_open()) {
        cout << "Error: Could not open " << csvFilename << endl;
        return;
    }
    
    string currentLine;
    int busRouteCount = 0;
    
    while (getline(inputFile, currentLine)) {
        if (currentLine.empty()) continue;
        
        vector<string> csvTokens = splitCSV(currentLine);
        if (csvTokens.size() < 5) continue;
        
        string startStationName = csvTokens[csvTokens.size() - 2];
        string endStationName = csvTokens[csvTokens.size() - 1];
        trim(startStationName);
        trim(endStationName);
        
        string normalizedStartStation = normalizeStationName(startStationName);
        string normalizedEndStation = normalizeStationName(endStationName);
        
        if (isNumber(normalizedStartStation) || isNumber(normalizedEndStation)) continue;
        
        int coordinateCount = csvTokens.size() - 3;
        if (coordinateCount < 4 || coordinateCount % 2 != 0) continue;
        
        busRouteCount++;
        
        double startLongitude = stod(csvTokens[1]);
        double startLatitude = stod(csvTokens[2]);
        
        int lastCoordinateIndex = csvTokens.size() - 3;
        double endLongitude = stod(csvTokens[lastCoordinateIndex - 1]);
        double endLatitude = stod(csvTokens[lastCoordinateIndex]);
        
        int startNodeId = transportNetwork.findOrAddNode(startLatitude, startLongitude, startStationName);
        int endNodeId = transportNetwork.findOrAddNode(endLatitude, endLongitude, endStationName);
        
        double totalRouteDistance = 0.0;
        for (int tokenIndex = 1; tokenIndex + 3 <= csvTokens.size() - 2; tokenIndex += 2) {
            double longitude1 = stod(csvTokens[tokenIndex]);
            double latitude1 = stod(csvTokens[tokenIndex + 1]);
            double longitude2 = stod(csvTokens[tokenIndex + 2]);
            double latitude2 = stod(csvTokens[tokenIndex + 3]);
            
            totalRouteDistance += haversineDistance(latitude1, longitude1, latitude2, longitude2);
        }
        
        transportNetwork.addEdge(startNodeId, endNodeId, busTransportMode, totalRouteDistance);
    }
    
    inputFile.close();
    cout << "Parsed " << busRouteCount << " " << getModeName(busTransportMode) 
         << " routes from " << csvFilename << endl;
}

void exportPathToKML(Graph &transportNetwork, vector<int> &routePath, string outputFilename) {
    ofstream outputFile(outputFilename);
    if (!outputFile.is_open()) {
        cout << "Error: Could not create " << outputFilename << endl;
        return;
    }
    
    outputFile << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    outputFile << "<kml xmlns=\"http://earth.google.com/kml/2.1\">\n";
    outputFile << "<Document>\n";
    outputFile << "<Placemark>\n";
    outputFile << "<name>Route</name>\n";
    outputFile << "<LineString>\n";
    outputFile << "<tessellate>1</tessellate>\n";
    outputFile << "<coordinates>\n";
    
    for (int pathIndex = routePath.size() - 1; pathIndex >= 0; pathIndex--) {
        int currentNodeId = routePath[pathIndex];
        outputFile << transportNetwork.nodes[currentNodeId].lon << "," 
             << transportNetwork.nodes[currentNodeId].lat << ",0\n";
    }
    
    outputFile << "</coordinates>\n";
    outputFile << "</LineString>\n";
    outputFile << "</Placemark>\n";
    outputFile << "</Document>\n";
    outputFile << "</kml>\n";
    
    outputFile.close();
    cout << "Exported path to " << outputFilename << endl;
}




