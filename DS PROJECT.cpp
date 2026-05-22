#include <iostream>
#include <string>
#include <unordered_map>
#include <map>
#include <stack>
#include <queue>
#include <vector>
using namespace std;

struct Property {
    int id;
    string ownerName;
    string city;
    string area;
    string type;
    double price;
    int bedrooms;
    string status;
};

struct Node {
    Property data;
    Node* next;
};

Node* head = NULL;

unordered_map<int, Property> propertyMap;
map<string, map<string, vector<Property>>> locationTree;
stack<vector<Property>> undoStack;
queue<string> visitQueue;

vector<Property> currentResults;

void displayProperty(Property p) {
    cout << "\n----------------------";
    cout << "\nID: " << p.id;
    cout << "\nOwner: " << p.ownerName;
    cout << "\nCity: " << p.city;
    cout << "\nArea: " << p.area;
    cout << "\nType: " << p.type;
    cout << "\nPrice: " << p.price;
    cout << "\nBedrooms: " << p.bedrooms;
    cout << "\nStatus: " << p.status;
    cout << "\n----------------------\n";
}

void addProperty() {
    Property p;

    cout << "Enter Property ID: ";
    cin >> p.id;
    cin.ignore();

    cout << "Enter Owner Name: ";
    getline(cin, p.ownerName);

    cout << "Enter City: ";
    getline(cin, p.city);

    cout << "Enter Area: ";
    getline(cin, p.area);

    cout << "Enter Type (House/Flat/Shop): ";
    getline(cin, p.type);

    cout << "Enter Price: ";
    cin >> p.price;

    cout << "Enter Bedrooms: ";
    cin >> p.bedrooms;
    cin.ignore();

    cout << "Enter Status (Sale/Rent/Sold): ";
    getline(cin, p.status);

    Node* newNode = new Node;
    newNode->data = p;
    newNode->next = head;
    head = newNode;

    propertyMap[p.id] = p;
    locationTree[p.city][p.area].push_back(p);

    cout << "\nProperty added successfully!\n";
}

void viewAllProperties() {
    Node* temp = head;

    if (temp == NULL) {
        cout << "\nNo properties available.\n";
        return;
    }

    while (temp != NULL) {
        displayProperty(temp->data);
        temp = temp->next;
    }
}

void searchByID() {
    int id;
    cout << "Enter Property ID: ";
    cin >> id;

    if (propertyMap.find(id) != propertyMap.end()) {
        displayProperty(propertyMap[id]);
    } else {
        cout << "\nProperty not found.\n";
    }
}

void searchByCity() {
    string city;
    cin.ignore();

    cout << "Enter City: ";
    getline(cin, city);

    undoStack.push(currentResults);
    currentResults.clear();

    Node* temp = head;

    while (temp != NULL) {
        if (temp->data.city == city) {
            currentResults.push_back(temp->data);
        }
        temp = temp->next;
    }

    if (currentResults.empty()) {
        cout << "\nNo properties found in this city.\n";
    } else {
        for (Property p : currentResults) {
            displayProperty(p);
        }
    }
}

void filterByPrice() {
    double maxPrice;

    cout << "Enter maximum price: ";
    cin >> maxPrice;

    undoStack.push(currentResults);
    currentResults.clear();

    Node* temp = head;

    while (temp != NULL) {
        if (temp->data.price <= maxPrice) {
            currentResults.push_back(temp->data);
        }
        temp = temp->next;
    }

    if (currentResults.empty()) {
        cout << "\nNo properties found under this price.\n";
    } else {
        for (Property p : currentResults) {
            displayProperty(p);
        }
    }
}

void recommendProperties() {
    string type, city;
    double budget;

    cin.ignore();

    cout << "Enter City: ";
    getline(cin, city);

    cout << "Enter Property Type: ";
    getline(cin, type);

    cout << "Enter Budget: ";
    cin >> budget;

    cout << "\nRecommended Properties:\n";

    Node* temp = head;
    bool found = false;

    while (temp != NULL) {
        if (temp->data.city == city &&
            temp->data.type == type &&
            temp->data.price <= budget) {

            displayProperty(temp->data);
            found = true;
        }

        temp = temp->next;
    }

    if (!found) {
        cout << "No recommendations found.\n";
    }
}

void undoLastSearch() {
    if (undoStack.empty()) {
        cout << "\nNo previous search/filter to undo.\n";
        return;
    }

    currentResults = undoStack.top();
    undoStack.pop();

    cout << "\nPrevious results restored:\n";

    if (currentResults.empty()) {
        cout << "No previous results.\n";
    } else {
        for (Property p : currentResults) {
            displayProperty(p);
        }
    }
}

void requestVisit() {
    int id;
    string name;

    cout << "Enter Property ID to visit: ";
    cin >> id;
    cin.ignore();

    if (propertyMap.find(id) == propertyMap.end()) {
        cout << "\nProperty not found.\n";
        return;
    }

    cout << "Enter Customer Name: ";
    getline(cin, name);

    string request = name + " requested visit for Property ID " + to_string(id);
    visitQueue.push(request);

    cout << "\nVisit request added successfully.\n";
}

void processVisitRequest() {
    if (visitQueue.empty()) {
        cout << "\nNo visit requests available.\n";
        return;
    }

    cout << "\nProcessing: " << visitQueue.front() << endl;
    visitQueue.pop();
}

void interactiveMapView() {
    string city;
    cin.ignore();

    cout << "Enter City for Map View: ";
    getline(cin, city);

    if (locationTree.find(city) == locationTree.end()) {
        cout << "\nCity not found.\n";
        return;
    }

    cout << "\n========= " << city << " Interactive Map View =========\n\n";

    vector<string> areas;
    int index = 1;

    for (auto area : locationTree[city]) {
        cout << "[" << index << "] " << area.first << "\t";

        areas.push_back(area.first);

        if (index % 2 == 0)
            cout << endl;

        index++;
    }

    int choice;

    cout << "\n\nSelect an area number to view properties: ";
    cin >> choice;

    if (choice < 1 || choice > areas.size()) {
        cout << "\nInvalid area choice.\n";
        return;
    }

    string selectedArea = areas[choice - 1];

    cout << "\nProperties in " << selectedArea << ":\n";

    for (Property p : locationTree[city][selectedArea]) {
        displayProperty(p);
    }
}

int main() {
    int choice;

    do {
        cout << "\n\n===== Real Estate Listing System =====";
        cout << "\n1. Add Property";
        cout << "\n2. View All Properties";
        cout << "\n3. Search Property by ID";
        cout << "\n4. Search Property by City";
        cout << "\n5. Filter by Price";
        cout << "\n6. Recommend Properties";
        cout << "\n7. Undo Last Search/Filter";
        cout << "\n8. Request Property Visit";
        cout << "\n9. Process Visit Request";
        cout << "\n10. Interactive Map View";
        cout << "\n11. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addProperty();
                break;

            case 2:
                viewAllProperties();
                break;

            case 3:
                searchByID();
                break;

            case 4:
                searchByCity();
                break;

            case 5:
                filterByPrice();
                break;

            case 6:
                recommendProperties();
                break;

            case 7:
                undoLastSearch();
                break;

            case 8:
                requestVisit();
                break;

            case 9:
                processVisitRequest();
                break;

            case 10:
                interactiveMapView();
                break;

            case 11:
                cout << "\nExiting program...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
        }

    } while (choice != 11);

    return 0;
}