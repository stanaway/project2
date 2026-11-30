#include "CampusGraph.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <cctype>
using namespace std;

//function to remove leading and trailing whitespace
static string trimWhitespace(const string& str)
{
    size_t first = 0;
    size_t last = str.length();

    while (first < last && isspace(static_cast<unsigned char>(str[first])))
    {
        first ++;
    }
    while (last > first && isspace(static_cast<unsigned char>(str[last - 1])))
    {
        last--;
    }
    return str.substr(first, last - first);
}

//function that comverts string to lowercase
static string toLower(const string& str)
{
    string cleaned = trimWhitespace(str);
    for (char& c : cleaned)
    {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return cleaned;
}

//constructor
CampusGraph::CampusGraph()
{
    connectionCount = 0;    //initializes connection count to 0
}

//loads buildings from buildings.txt
void CampusGraph::loadBuildings(const string& fileName, const string& displayFileName)
{
    ifstream file(fileName);

    if (!file.is_open())    //if no file
    {
        cout << "[ERROR] Could not open buildings file." << endl;
        return;
    }

    string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;

    //read file
    while (getline(file, line))
    {
        lineNumber++;
        string cleanedLine = trimWhitespace(line);

        if (cleanedLine.empty() || cleanedLine == "#")  //if line empty or comment
        {
            continue;
        }

        if (findBuildingIndex(cleanedLine) != -1)   //if already present in buildings
        {
            rejected++;
            cout << "[WARNING] " << displayFileName << ", line " << lineNumber << ": Duplicate building name." << endl;
            continue;
        }

        if (addBuilding(cleanedLine))
        {
            accepted++;
        }
        else//if invalid
        {
            rejected++;
            cout << "[WARNING] " << displayFileName << ", line " << lineNumber << ": Invalid building name." << endl;
        }
    }

    file.close();

    cout << "\n------ BUILDING LOADING SUMMARY ------" << endl;
    cout << "Accepted records: " << accepted << endl;
    cout << "Rejected records: " << rejected << endl;
}

//loads connections from connections.txt
void CampusGraph::loadConnections(const string& fileName, const string& displayFileName)
{
    ifstream file(fileName);

    if (!file.is_open())    //if no file
    {
        cout << "[ERROR] Could not open connections file." << endl;
        return;
    }

    string line;
    int lineNumber = 0;
    int accepted = 0;
    int rejected = 0;

    while (getline(file, line))
    {
        lineNumber++;
        string cleanedLine = trimWhitespace(line);

        if (cleanedLine.empty() || cleanedLine == "#")  //if line empty or comment
        {
            continue;
        }

        size_t separator = cleanedLine.find('|');
        if (separator == string::npos)  //if error finding separator
        {
            rejected++;
            cout << "[WARNING] " << displayFileName << ", line " << lineNumber << ": Missing '|' separator." << endl;
            continue;
        }

        size_t secondSeparator = cleanedLine.find('|', separator + 1);
        if (secondSeparator != string::npos) //if another separator in line found
        {
            rejected++;
            cout << "[WARNING] " << displayFileName << ", line " << lineNumber << ": Extra fields found!" << endl;
            continue;
        }

        string buildingA = trimWhitespace(cleanedLine.substr(0, separator));
        string buildingB = trimWhitespace(cleanedLine.substr(separator + 1));

        if (buildingA.empty() || buildingB.empty()) //compare strings
        {
            rejected++;
            cout << "[WARNING] " << displayFileName << ", line " << lineNumber << ": Building name cannot be empty!" << endl;
            continue;
        }

        if (addConnection(buildingA, buildingB))
        {
            accepted++;
        }
        else
        {
            rejected++;
            cout << "[WARNING] " << displayFileName << ", line " << lineNumber << ": Failed to add connection." << endl;
        }
    }

    file.close();

    cout << "\n------ CONNECTION LOADING SUMMARY  ------" << endl;
    cout << "Accepted Records: " << accepted << endl;
    cout << "Rejected records: " << rejected << endl;
}

//returns index of building searched by case insensitive name, or -1 if not found
int CampusGraph::findBuildingIndex(const string& name) const
{
    string target = toLower(name);

    for (size_t i = 0; i < buildings.size(); i++)
    {
        if (toLower(buildings[i].name) == target)
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}

//adds building to vector, if not empty and not duplicate
bool CampusGraph::addBuilding(const string& buildingName)
{
    string cleanedName = trimWhitespace(buildingName);

    if (cleanedName.empty())
    {
        return false;   //return false if empty
    }

    if (findBuildingIndex(cleanedName) != -1)
    {
        return false;   //return false if duplicate
    }

    BuildingNode newNode;
    newNode.name = cleanedName;
    buildings.push_back(newNode);   //add new node to buildings vector

    return true;    //return true if successful
}

//adds connection between two valid buildings
bool CampusGraph::addConnection(const string& buildingA, const string& buildingB)
{
    int indexA = findBuildingIndex(buildingA);
    int indexB = findBuildingIndex(buildingB);

    if (indexA == -1 || indexB == -1 || indexA == indexB)
    {
        return false;   //returns false to reject invalid or if both are the same
    }

    //checks for duplicates already in neighbor vector
    string targetB = toLower(buildings[indexB].name);
    for (const string& neighbor : buildings[indexA].neighbors)
    {
        if (toLower(neighbor) == targetB)
        {
            return false;   //returns false if duplicate found
        }
    }

    //adds building name to each others adjacency lists
    buildings[indexA].neighbors.push_back(buildings[indexB].name);
    buildings[indexB].neighbors.push_back(buildings[indexA].name);
    connectionCount++;  //and increases connection count of campusgraph object

    return true;    //returns true if successful
}

//displays each building and vectors, with loops, checking if empty first
void CampusGraph::displayGraph() const
{
    if (buildings.empty())
    {
        cout << "Campus graph is empty." << endl;
        return;     //returns early if empty, no loop iterations needed
    }

    cout << "\n ------ CAMPUS GRAPH ------" << endl;

    for (size_t i = 0; i < buildings.size(); ++i)   //loops through buildings
    {
        cout << buildings[i].name << ": ";
        if (buildings[i].neighbors.empty())
        {
            cout << "[NO CONNECTIONS]";     //no connections if neighbors is empty
        }
        else
        {
            for (size_t j = 0; j < buildings[i].neighbors.size(); ++j)  //loops through neighbors of current building
            {
                cout << buildings[i].neighbors[j];  //prints connections

                if (j + 1 < buildings[i].neighbors.size())
                {
                    cout << ", ";   //if not last
                }
            }
        }
        cout << endl;
    }
}

//displays counts and degrees of graph, using loop, checking if empty firsst
void CampusGraph::displayCountsAndDegrees() const
{
    if (buildings.empty())
    {
        cout << "Campus graph is empty!" << endl;
        return;     //returns early if empty, no loop iterations needed
    }

    cout << "------ GRAPH COUNTS AND DEGREES ------" << endl;

    for (size_t i = 0; i < buildings.size(); i++)   //loops through buildings
    {
        cout << buildings[i].name << " | DEGREE: " << buildings[i].neighbors.size() << endl;    //print degree of each
    }

    cout << "\nTOTAL BUILDINGS: " << buildings.size() << endl;  //print size of buildings vector
    cout << "TOTAL CONNECTIONS: " << connectionCount << endl;   //prints conenctioncount int
}

//bfs search in graph, to display all reachable buildings also connection dist
void CampusGraph::findReachable(const string& startName) const
{
    int startIndex = findBuildingIndex(startName);
    if (startIndex == -1)
    {
        cout << "[ERROR] Building " << startName << " not found in graph." << endl;
        return;     //exit early if invalid input
    }

    vector<bool> visited(buildings.size(), false);  //create vector of booleans, to track if visited yet
    vector<int> distance(buildings.size(), 0);      //create vector of ints, to track distance
    queue<int> q;   //create queue of ints to hold indices

    //begin w startindex
    visited[startIndex] = true;
    q.push(startIndex);

    cout << "\n------ REACHABLE BUILDINGS (B.F.S. FROM " << buildings[startIndex].name << ") ------" << endl;
    int reachableCount = 0; //counter

    while (!q.empty())
    {
        int cur = q.front();
        q.pop();
        reachableCount++;   //increment

        cout << buildings[cur].name << " (distance " << distance[cur] << ")" << endl;

        for (const string& neighbor : buildings[cur].neighbors)
        {
            int nIndex = findBuildingIndex(neighbor);
            if (nIndex != -1 && !visited[nIndex])   //if valid and unvisited index
            {
                visited[nIndex] = true; //mark as visited
                distance[nIndex] = distance[cur] + 1;   //distance is current dist + 1
                q.push(nIndex); //push unvisited neighbor to queue
            }
        }
    }

    cout << "Reachable: " << reachableCount << " of " << buildings.size() << " buildings." << endl; //print reachable info
}

//finds shortest path between start and dest building using bfs
void CampusGraph::findShortestPath(const string& startName, const string& destName) const
{
    int startGraphIndex = findBuildingIndex(startName);
    int destGraphIndex = findBuildingIndex(destName);

    //check if start or dest buildings exist
    if (startGraphIndex == -1) {
        cout << "[ERROR] Building " << startName << " not found in graph." << endl;
        return;
    }
    if (destGraphIndex == -1) {
        cout << "[ERROR] Building " << destName << " not found in graph." << endl;
        return;
    }

    //if start and destination are same building
    if (startGraphIndex == destGraphIndex) {
    cout << "\n------ SHORTEST PATH ------" << endl;
        cout << buildings[startGraphIndex].name << endl;
        cout << "Number of connections: 0" << endl;
    }

    vector<bool> visited(buildings.size(), false);  //travk visited nodes
    vector<int> parent(buildings.size(), -1);       //track parenmt indices to rebuild path
    queue<int> q;

    //begin bfs search at start index
    visited[startGraphIndex] = true;
    q.push(startGraphIndex);

    bool pathFound = false;

    while (!q.empty()) {
        int cur = q.front();
        q.pop();

        if (cur == destGraphIndex) {
            pathFound = true;
            break;
        }

        for (const string& neighbor : buildings[cur].neighbors) {
            int nIndex = findBuildingIndex(neighbor);
            if (nIndex != -1 && !visited[nIndex]) {
                //if valid and unvisited neighbor
                visited[nIndex] = true;
                parent[nIndex] = cur;   //store parent node index
                q.push(nIndex);
            }
        }
    }

    //if destination never reached, function hasnt returned yet
    if (!pathFound && parent[destGraphIndex] != -1) {
        cout << "\n[ERROR] No path exists between " << buildings[startGraphIndex].name << " and " << destName << "." << endl;
        return;
    }

    //reconstruct parh backwards using parent tracking vector
    vector<int> path;
    int currNode = destGraphIndex;
    while (currNode != -1) {
        path.push_back(currNode);
        currNode = parent[currNode];
    }

    cout << "\n------ SHORTEST PATH ------" << endl;

    //print path from start to destination
    for (int i = static_cast<int>(path.size()) - 1; i >= 0; --i) {
        cout << buildings[path[i]].name << endl;
    }

    cout << "Number of connections: " << path.size() - 1 << endl;
}

//displays graph connectivity report
void CampusGraph::displayConnectivityReport() const
{
    //handle empty graph edge case with zero totals
    if (buildings.empty()) {
        cout << "\n------ GRAPH CONNECTIVITY REPORT ------" << endl;
        cout << "Campus graph is empty." << endl;
        cout << "Total buildings: 0" << endl;
        cout << "Total connections: 0" << endl;
        cout << "Highest degree (0): None" << endl;
        cout << "Isolated buildings: None" << endl;
        cout << "Connected components: 0" << endl;
        return; //returns early after displaying all totals of zero
    }

    //find max degree
    size_t maxDegree = 0;
    for (size_t i = 0; i < buildings.size(); ++i) {
        if (buildings[i].neighbors.size() > maxDegree) {
            maxDegree = buildings[i].neighbors.size();
        }
    }

    //collect buildings tied for max degree and isolated buildings
    vector<string> maxDegreeBuildings;
    vector<string> isolatedBuildings;

    for (size_t i = 0; i < buildings.size(); ++i) {
        if (buildings[i].neighbors.size() == maxDegree) {
            maxDegreeBuildings.push_back(buildings[i].name);
        }
        if (buildings[i].neighbors.size() == 0) {
            isolatedBuildings.push_back(buildings[i].name);
        }
    }

    //calculate connected components using bfs traversal
    vector<bool> visited(buildings.size(), false);
    int componentsCount = 0;

    for (size_t i = 0; i < buildings.size(); ++i) {
        if (!visited[i]) {
            componentsCount++;  //new component found!
            queue<int> q;
            q.push(static_cast<int>(i));
            visited[i] = true;

            while (!q.empty()) {
                int cur = q.front();
                q.pop();

                for (const string& neighbor : buildings[cur].neighbors) {
                    int nIndex = findBuildingIndex(neighbor);
                    if (nIndex != -1 && !visited[nIndex]) {
                        visited[nIndex] = true;
                        q.push(nIndex);
                    }
                }
            }
        }
    }

    cout << "\n------ GRAPH CONNECTIVITY REPORT ------" << endl;
    cout << "Total buildings: " << buildings.size() << endl;
    cout << "Total connections: " << connectionCount << endl;

    //print highest degree building/buildings
    cout << " Highest degree (" << maxDegree << "):";
    if (maxDegreeBuildings.empty()) {
        cout << "None" << endl;
    }
    else {
        for (size_t i = 0; i < maxDegreeBuildings.size(); ++i) {
            cout << maxDegreeBuildings[i];
            if (i + 1 < maxDegreeBuildings.size()) {
                cout << ", ";
            }
        }
        cout << endl;
    }

    //print isolated building/buildings
    cout << "Isolated buildings: ";
    if (isolatedBuildings.empty()) {
        cout << "None" << endl;
    }
    else {
        for (size_t i = 0; i < isolatedBuildings.size(); ++i) {
            cout << isolatedBuildings[i];
            if (i + 1 < isolatedBuildings.size()) {
                cout << ", ";
            }
        }
        cout << endl;
    }
    cout << "Connected components: " << componentsCount << endl;
}
