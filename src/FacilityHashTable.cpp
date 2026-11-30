#include "FacilityHashTable.h"
#include "Facility.h"
#include <iostream>
#include <vector>
#include <cctype>
#include <string>
#include <iomanip>


using namespace std;


FacilityHashTable::FacilityHashTable(){
    capacity = 15;
    entryCount = 0;
    collisionCount = 0;

    buckets.resize(15, nullptr);

}

size_t FacilityHashTable::hashFunction(const string& id){
    string input = id;
    string numPart = "";

    for(char c : input){//extracts the numerical part char by char
        if(isdigit(c)){
            numPart += c;
        }
    }

    int num = stoi(numPart); //converts the numerical part to integer

    int bucketIndex = num % capacity;

    return bucketIndex;


}

FacilityHashTable::~FacilityHashTable(){

    for(int i = 0; i < capacity; i++){
        Node* curr = buckets[i];

        while(curr != nullptr){
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

}

bool FacilityHashTable::insert(const Facility& facility){
    string id = facility.getFacilityID();

    if(!isValidID(id)){
        return false;
    }

    for(char& c : id){
        c = toupper(static_cast<unsigned char> (c)); //avoids negative char values
    }

    Facility newFacility = facility;
    newFacility.setFacilityID(id);
    
    

    if(search(id) != nullptr){//if a duplicate is found -> return false
        return false;
    }

    size_t bucketIndex = hashFunction(id);
    if(buckets[bucketIndex] != nullptr){//if bucket is occupied, increment collisionCount
        collisionCount++;
    }



    facilities.push_back(newFacility); //preserves the order in which the facilities are inserted
    
    Node* newNode = new Node(facilities.size() - 1);
    newNode->next = buckets[bucketIndex]; //points to the current first node
    buckets[bucketIndex] = newNode; //bucket points to the newNode

    entryCount++;
    return true;


}

Facility* FacilityHashTable::search(const string& id){
    string searchID = id;

    for(char& c : searchID){
        c = toupper(static_cast<unsigned char> (c)); //avoids negative char values
    }

    size_t bucketIndex = hashFunction(searchID);
    Node* curr = buckets[bucketIndex];

    while(curr != nullptr){
        Facility* currFacility = &facilities[curr->facilityIndex]; //finds the actual Facility object in the vector and creates a pointer and points to it

        if(currFacility->getFacilityID() == searchID){
            return currFacility;
        }
        else{
            curr = curr->next;
        }
    }

    return nullptr;
}

bool FacilityHashTable::isValidID(const string& id){
    if(id.length() != 4){//returns false if id length is not 4
        return false;
    }
    
    if(toupper(static_cast<unsigned char>(id[0])) != 'F'){//returns false if the first char of the id is not 'F'
        return false;
    }

    for(int i = 1; i < 4; i++){//loops through the numerical part of the id
        if(!isdigit(static_cast<unsigned char>(id[i]))){//returns false if the 1st, 2nd, and 3rd char of the id is not numbers
            return false;
        }
    }

    return true;
}


void FacilityHashTable::searchByName(const string& name){

    int matchCount = 0;

    for(size_t i = 0; i < facilities.size(); i++){
        string facilityName = facilities[i].getFacilityName();

        if(facilityName.length() != name.length()){ //if the names have different lengths, it gets skipped
            continue;
        }

        bool match = true;

        for(size_t j = 0; j < name.length(); j++){ 
            if(tolower(static_cast<unsigned char>(facilityName[j])) != tolower(static_cast<unsigned char>(name[j]))){ //compares each character while ignoring capitalization
                match = false;
                break;
            }
        }

        if(match){
            facilities[i].display();
            matchCount++;
        }

    }
    cout << "Matches found: " << matchCount << endl;

}

void FacilityHashTable::searchByCategory(const string& category){
    int matchCount = 0;

    for(size_t i = 0; i < facilities.size(); i++){
        string facilityCategory = facilities[i].getCategory();

        if(facilityCategory.length() != category.length()){ //if the categories have different lengths, it gets skipped
            continue;
        }

        bool match = true;

        for(size_t j = 0; j < category.length(); j++){ 
            if(tolower(static_cast<unsigned char>(facilityCategory[j])) != tolower(static_cast<unsigned char>(category[j]))){ //compares each character while ignoring capitalization
                match = false;
                break;
            }
        }

        if(match){
            facilities[i].display();
            matchCount++;
        }

    }
    cout << "Matches found: " << matchCount << endl;

}

void FacilityHashTable::displayCategoryReport(){
    
    if(facilities.empty()){
        cout << "There are no facilities available to create a facility report!" << endl;
        cout << "Total Number of Facilities: 0" << endl;
        return;
    }


    vector<string> categories;
    vector<int> counts;

    int totalNumOfFacilities = facilities.size();

    for(size_t i = 0; i < facilities.size(); i++){ //goes through every facility in the facilities vector
        string currCategory = facilities[i].getCategory();// gets the category of the current facility
        bool found = false;

        for(size_t j = 0; j < categories.size(); j++){//compare the currCategory with categories already stored
            if(categories[j].length() != currCategory.length()){// if their lengths are not equal, they cannot be equal
                continue;
            }

            bool match = true;

            for(size_t k = 0; k < currCategory.length(); k++){//compare each cahr of the 2 category names
                if(tolower(static_cast<unsigned char>(categories[j][k])) != tolower(static_cast<unsigned char>(currCategory[k]))){ //convert both chars to lowercase before comparing and then compare them
                    match = false; //if the condition above is satisfied, that means there are different characters, whcih means the categories do not match
                    break; //stop comparing chars
                }
            }

            if(match){ //if all chars matched, this category already exists
                counts[j]++; //increase the count for this existing category
                found = true;//change 'found' to true to mark that we found the category
                break; //stop the search
            }
        }

        if(!found){//if category was not found
            categories.push_back(currCategory);//add its original spelling to the category list
            counts.push_back(1);
        }
    }

    cout << "----- FACILITY CATEGORY REPORT -----"  << endl;
    for(size_t i = 0; i < categories.size(); i++){
        double percentage = (static_cast<double>(counts[i]) / totalNumOfFacilities) * 100;

        if(counts[i] == 1){
            cout << categories[i] << ": " << counts[i] << " facility (" << fixed << setprecision(1) << percentage << "%)" << endl;
        }
        
        else{
            cout << categories[i] << ": " << counts[i] << " facilities (" << fixed << setprecision(1) << percentage << "%)" << endl;

        }

    }

    cout << "Total facilities: " << totalNumOfFacilities << endl;


}


void FacilityHashTable::displayAll(){
    for(size_t i = 0; i < facilities.size(); i++){
        facilities[i].display();
    }

}

void FacilityHashTable::displayDiagnostics(){

    cout << "Hash Table Capacity: " << capacity << endl;
    cout << "Number of Entries: " << entryCount << endl;
    cout << "Number of Collisions: " << collisionCount << endl;


}
