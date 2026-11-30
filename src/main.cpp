#include "Facility.h"
#include "FacilityManager.h"
#include "FacilityHashTable.h"
#include "CampusGraph.h"
#include "DepartmentTree.h"
#include <iostream>
#include <string>

using namespace std;

void displayMenu(){

    cout << "\n---------------------------- Smart Campus Navigation and Facility Analytics System ----------------------------" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "18. Exit" << endl;



}

int main(int argc, char* argv[]){
    string folder = "data/";
    if(argc > 1){
        folder = string(argv[1]) + "/";
    }

    FacilityHashTable facilityHTable;
    FacilityManager facilityManager;
    DepartmentTree deptTree;
    CampusGraph campusGraph;

    campusGraph.loadBuildings(folder + "buildings.txt");
    campusGraph.loadConnections(folder + "connections.txt");
    facilityManager.loadFacilities(folder + "facilities.txt", facilityHTable);
    deptTree.loadFromFile(folder + "departments.txt");
    

    int choice = 0;

    do{
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore(10000, '\n');    //to fix issues in switch case

        switch(choice){
            case 1:
                facilityHTable.displayAll();
                break;

            case 2:{
                string id;
                cout << "Enter Facility ID: ";
                cin >> id;

                Facility* result = facilityHTable.search(id);

                if(result != nullptr){
                    result->display();
                }
                else{
                    cout << "Facility ID not found!" << endl;
                }
                break;
            }

            case 3: {
                string name;
                cout << "Enter facility name: ";
                getline(cin, name);

                facilityHTable.searchByName(name);
                break;
            }

            case 4:{
                string category;
                cout << "Enter facility category: ";
                getline(cin, category);

                facilityHTable.searchByCategory(category);
                break;
            }

            case 5:
            {
                //display campus graph
                campusGraph.displayGraph();
                break;

                
            }

            case 6:
                campusGraph.displayCountsAndDegrees();
                break;

            case 7://bfs find reachanble buildings
                {
                string startBuilding;

                cout << "Enter starting building name: ";
                getline(cin, startBuilding);
                if (startBuilding.empty()){
                    cout << "[ERROR] Building name cannot be empty." << endl;
                }
                else
                {
                    campusGraph.findReachable(startBuilding);
                }
                break;
                }

            case 8: //find shortest path using bfs
            {
                string startBuilding;
                string destBuilding;

                cout << "Enter starting building name: ";
                getline(cin, startBuilding);
                if (startBuilding.empty()) {
                    cout << "[ERROR] Building name cannot be empty." << endl;
                    break;
                }

                cout << "Enter destination building name: ";
                getline(cin, destBuilding);
                if (destBuilding.empty()) {
                    cout << "[ERROR] Building name cannot be empty." << endl;
                    break;
                }

                //call campus graph shortest path method
                campusGraph.findShortestPath(startBuilding, destBuilding);
                break;
            }

            case 9:
                break;

            case 10:
                break;

            case 11:
                break;

            case 12:
                break;

            case 13:
                break;

            case 14:
                break;

            case 15:
                break;

            case 16:
                facilityHTable.displayCategoryReport();
                break;

            case 17:    //graph connectivity report
                campusGraph.displayConnectivityReport();
                break;

            case 18:
                cout << "Exiting the program..." << endl;
                break;

            default:
                cout << "Invalid choice. Please try again." << endl;

        }

    } while(choice != 18);

    

    return 0;


}
