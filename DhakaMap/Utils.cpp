#include "Utils.h"
#include <cmath>
#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

string getModeName(Mode transportMode) {
    switch(transportMode) {
        case MODE_WALK: return "Walk";
        case MODE_CAR: return "Car";
        case MODE_METRO: return "Metro";
        case MODE_BIKOLPO: return "Bikolpo Bus";
        case MODE_UTTARA: return "Uttara Bus";
        default: return "Unknown";
    }
}

double haversineDistance(double latitude1, double longitude1, double latitude2, double longitude2) {
    double latitudeDifference = (latitude2 - latitude1) * PI / 180.0;
    double longitudeDifference = (longitude2 - longitude1) * PI / 180.0;
    
    latitude1 = latitude1 * PI / 180.0;
    latitude2 = latitude2 * PI / 180.0;
    
    double haversineValue = sin(latitudeDifference/2) * sin(latitudeDifference/2) +
               cos(latitude1) * cos(latitude2) *
               sin(longitudeDifference/2) * sin(longitudeDifference/2);
    
    double centralAngle = 2 * atan2(sqrt(haversineValue), sqrt(1-haversineValue));
    
    return EARTH_RADIUS_KM * centralAngle;
}

int parseTime(string timeString) {
    int hourValue, minuteValue;
    char colonSeparator, spaceSeparator;
    string periodIndicator;
    
    stringstream timeStream(timeString);
    timeStream >> hourValue >> colonSeparator >> minuteValue >> periodIndicator;
    
    if (timeStream.fail() || colonSeparator != ':') {
        return -1;
    }
    
    transform(periodIndicator.begin(), periodIndicator.end(), periodIndicator.begin(), ::toupper);
    
    if (periodIndicator == "PM") {
        if (hourValue != 12) hourValue += 12;
    } else if (periodIndicator == "AM") {
        if (hourValue == 12) hourValue = 0;
    } else {
        return -1;
    }
    
    int totalMinutesFromMidnight = hourValue * 60 + minuteValue;
    
    if (totalMinutesFromMidnight < 0 || totalMinutesFromMidnight >= 24 * 60) {
        return -1;
    }
    
    return totalMinutesFromMidnight;
}

string formatTime(int minutesFromMidnight) {
    int hourValue = (minutesFromMidnight / 60) % 24;
    int minuteValue = minutesFromMidnight % 60;
    
    string periodIndicator = "AM";
    int displayHourValue = hourValue;
    
    if (hourValue >= 12) {
        periodIndicator = "PM";
        if (hourValue > 12) displayHourValue = hourValue - 12;
    }
    if (displayHourValue == 0) displayHourValue = 12;
    
    stringstream formattedTimeStream;
    formattedTimeStream << displayHourValue << ":";
    if (minuteValue < 10) formattedTimeStream << "0";
    formattedTimeStream << minuteValue << " " << periodIndicator;
    
    return formattedTimeStream.str();
}

double getWaitingTime(int currentTimeInMinutes, Mode transportMode) {
    if (transportMode == MODE_CAR || transportMode == MODE_WALK) {
        return 0.0;
    }
    
    if (currentTimeInMinutes < SCHEDULE_START_MIN || currentTimeInMinutes >= SCHEDULE_END_MIN) {
        return INF;
    }
    
    int elapsedMinutesSinceStart = currentTimeInMinutes - SCHEDULE_START_MIN;
    
    int minutesUntilNextDeparture = SCHEDULE_INTERVAL_MIN - (elapsedMinutesSinceStart % SCHEDULE_INTERVAL_MIN);
    
    if (minutesUntilNextDeparture == SCHEDULE_INTERVAL_MIN) {
        minutesUntilNextDeparture = 0;
    }
    
    return (double)minutesUntilNextDeparture;
}

double getWaitingTimeProblem6(int currentTimeInMinutes, Mode transportMode) {
    if (transportMode == MODE_CAR || transportMode == MODE_WALK) {
        return 0.0;
    }
    
    int serviceStartTime, serviceEndTime, departureInterval;
    
    switch(transportMode) {
        case MODE_METRO:
            serviceStartTime = METRO_START_MIN;
            serviceEndTime = METRO_END_MIN;
            departureInterval = METRO_INTERVAL_MIN;
            break;
        case MODE_BIKOLPO:
            serviceStartTime = BIKOLPO_START_MIN;
            serviceEndTime = BIKOLPO_END_MIN;
            departureInterval = BIKOLPO_INTERVAL_MIN;
            break;
        case MODE_UTTARA:
            serviceStartTime = UTTARA_START_MIN;
            serviceEndTime = UTTARA_END_MIN;
            departureInterval = UTTARA_INTERVAL_MIN;
            break;
        default:
            return 0.0;
    }
    
    if (currentTimeInMinutes < serviceStartTime || currentTimeInMinutes >= serviceEndTime) {
        return INF;
    }
    
    int elapsedMinutesSinceStart = currentTimeInMinutes - serviceStartTime;
    int minutesUntilNextDeparture = departureInterval - (elapsedMinutesSinceStart % departureInterval);
    
    if (minutesUntilNextDeparture == departureInterval) {
        minutesUntilNextDeparture = 0;
    }
    
    return (double)minutesUntilNextDeparture;
}

void trim(string &textString) {
    textString.erase(textString.begin(), find_if(textString.begin(), textString.end(), [](unsigned char ch) {
        return !isspace(ch);
    }));
    
    textString.erase(find_if(textString.rbegin(), textString.rend(), [](unsigned char ch) {
        return !isspace(ch);
    }).base(), textString.end());
}

string normalizeStationName(string stationName) {
    trim(stationName);
    
    stationName.erase(remove(stationName.begin(), stationName.end(), ' '), stationName.end());
    transform(stationName.begin(), stationName.end(), stationName.begin(), ::tolower);
    
    return stationName;
}

vector<string> splitCSV(string csvLine) {
    vector<string> parsedTokens;
    stringstream lineStream(csvLine);
    string currentToken;
    
    while (getline(lineStream, currentToken, ',')) {
        trim(currentToken);
        parsedTokens.push_back(currentToken);
    }
    
    return parsedTokens;
}

bool isNumber(string inputString) {
    if (inputString.empty()) return false;
    
    trim(inputString);
    if (inputString.empty()) return false;
    
    char* endPointer = nullptr;
    strtod(inputString.c_str(), &endPointer);
    
    return endPointer != nullptr && *endPointer == '\0';
}