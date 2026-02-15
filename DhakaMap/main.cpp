#include <iostream>
#include <string>
#include "Graph.h"
#include "Utils.h"

using namespace std;

int main() {
    cout << "Network Created" << endl;
    Graph transportNetwork;
    parseRoadmapCSV(transportNetwork, "dataset/Roadmap-Dhaka.csv");
    parseMetroCSV(transportNetwork, "dataset/Routemap-DhakaMetroRail.csv");
    parseBusCSV(transportNetwork, "dataset/Routemap-BikolpoBus.csv", MODE_BIKOLPO);
    parseBusCSV(transportNetwork, "dataset/Routemap-UttaraBus.csv", MODE_UTTARA);
    
    cout << "\nTotal nodes in graph: " << transportNetwork.nodes.size() << endl;
    int totalEdgeCount = 0;
    for (auto &adjacencyList : transportNetwork.adjList) {
        totalEdgeCount += adjacencyList.size();
    }
    cout << "Total edges in graph: " << totalEdgeCount << endl;
    
    if (transportNetwork.nodes.empty()) {
        cout << "Error: No nodes loaded. Please check CSV files." << endl;
        return 1;
    }
    
    while (true) {
        cout << "\n╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║              Dhaka Route Optimization System               ║" << endl;
        cout << "╠════════════════════════════════════════════════════════════╣" << endl;
        cout << "║  [1] Shortest Car Route                     [Problem 1]    ║" << endl;
        cout << "║  [2] Cheapest Route (Car + Metro)           [Problem 2]    ║" << endl;
        cout << "║  [3] Cheapest Route (All Modes)             [Problem 3]    ║" << endl;
        cout << "║  [4] Cheapest with Schedules                [Problem 4]    ║" << endl;
        cout << "║  [5] Fastest with Schedules                 [Problem 5]    ║" << endl;
        cout << "║  [6] Cheapest with Deadline                 [Problem 6]    ║" << endl;
        cout << "║  [7] Exit                                                  ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;
        
        int userChoice;
        cout << "\n Enter your choice: ";
        cin >> userChoice;
        
        if (userChoice == 7) {
            cout << "\nGoodbye!\n" << endl;
            break;
        }
        
        double sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude;
        
        cout << "\nEnter source latitude and longitude: ";
        cin >> sourceLatitude >> sourceLongitude;
        
        cout << "Enter destination latitude and longitude: ";
        cin >> destinationLatitude >> destinationLongitude;
        
        switch (userChoice) {
            case 1:
                solveProblem1(transportNetwork, sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude);
                break;
                
            case 2:
                solveProblem2(transportNetwork, sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude);
                break;
                
            case 3:
                solveProblem3(transportNetwork, sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude);
                break;
                
            case 4: {
                string startTimeInput;
                cout << "Enter starting time (e.g., '5:43 PM' or '9:30 AM'): ";
                cin.ignore();
                getline(cin, startTimeInput);
                
                int startTimeInMinutes = parseTime(startTimeInput);
                if (startTimeInMinutes < 0) {
                    cout << "Invalid time format. Please use format like '5:43 PM'" << endl;
                    break;
                }
                
                solveProblem4(transportNetwork, sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude, startTimeInMinutes);
                break;
            }
                
            case 5: {
                string startTimeInput;
                cout << "Enter starting time (e.g., '5:43 PM' or '9:30 AM'): ";
                cin.ignore();
                getline(cin, startTimeInput);
                
                int startTimeInMinutes = parseTime(startTimeInput);
                if (startTimeInMinutes < 0) {
                    cout << "Invalid time format. Please use format like '5:43 PM'" << endl;
                    break;
                }
                
                solveProblem5(transportNetwork, sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude, startTimeInMinutes);
                break;
            }
                
            case 6: {
                string startTimeInput, deadlineTimeInput;
                
                cout << "Enter starting time (e.g., '5:43 PM' or '9:30 AM'): ";
                cin.ignore();
                getline(cin, startTimeInput);
                
                int startTimeInMinutes = parseTime(startTimeInput);
                if (startTimeInMinutes < 0) {
                    cout << "Invalid time format." << endl;
                    break;
                }
                
                cout << "Enter deadline time (e.g., '8:12 PM' or '11:00 AM'): ";
                getline(cin, deadlineTimeInput);
                
                int deadlineTimeInMinutes = parseTime(deadlineTimeInput);
                if (deadlineTimeInMinutes < 0) {
                    cout << "Invalid deadline format." << endl;
                    break;
                }
                
                solveProblem6(transportNetwork, sourceLatitude, sourceLongitude, destinationLatitude, destinationLongitude, 
                             startTimeInMinutes, deadlineTimeInMinutes);
                break;
            }
                
            default:
                cout << "Invalid choice. Please select 1-7." << endl;
                break;
        }
    }
    
    return 0;
}