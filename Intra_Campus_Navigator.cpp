void pause() {
    char dummy[10];
    readText("\nPress Enter to go back to the menu...", dummy, 10);
}

void loadDefaultCampus(CampusNavigator &campus) {

    const char *places[] = {
        "Gate1", "Entry", "MacLab", "ERPCell", "Library",
        "GirlsWashroom1", "Hall1", "OfficeRoom1", "Lab2",
        "GirlsWashroom2", "BoysWashroom1", "Hall2", "Office2",
        "Lab1", "BoysWashroom2", "Out", "LiftStair",
        "Class1", "Class2", "Class3", "Class4", "Class5",
        "SportsGround", "Gate2", "SeatingArea", "Canteen"
    };

    int count = sizeof(places) / sizeof(places[0]);
    for (int i = 0; i < count; i++)
        campus.addLocation(places[i], true);

    campus.addEdge("Gate1", "Entry", 3, true);
    campus.addEdge("Entry", "MacLab", 2, true);
    campus.addEdge("MacLab", "ERPCell", 3, true);
    campus.addEdge("ERPCell", "Library", 3, true);
    campus.addEdge("ERPCell", "GirlsWashroom1", 2, true);
    campus.addEdge("GirlsWashroom1", "Hall1", 4, true);
    campus.addEdge("Hall1", "OfficeRoom1", 2, true);
    campus.addEdge("OfficeRoom1", "Lab2", 4, true);
    campus.addEdge("Lab2", "GirlsWashroom2", 2, true);
    campus.addEdge("OfficeRoom1", "LiftStair", 3, true);
    campus.addEdge("Entry", "BoysWashroom1", 2, true);
    campus.addEdge("Entry", "Hall2", 3, true);
    campus.addEdge("Hall2", "Office2", 4, true);
    campus.addEdge("Office2", "Lab1", 4, true);
    campus.addEdge("Office2", "LiftStair", 3, true);
    campus.addEdge("Lab1", "BoysWashroom2", 3, true);
    campus.addEdge("BoysWashroom2", "Out", 2, true);
    campus.addEdge("Lab2", "Class1", 3, true);
    campus.addEdge("Class1", "Class2", 3, true);
    campus.addEdge("Class2", "Class3", 3, true);
    campus.addEdge("Class3", "Class4", 3, true);
    campus.addEdge("Class4", "Class5", 3, true);
    campus.addEdge("Class5", "Lab1", 3, true);
    campus.addEdge("Entry", "SportsGround", 15, true);
    campus.addEdge("SportsGround", "Gate2", 4, true);
    campus.addEdge("LiftStair", "SeatingArea", 2, true);
    campus.addEdge("LiftStair", "Canteen", 5, true);
    campus.addEdge("GirlsWashroom2", "Out", 2, true);
}

int main() {

    CampusNavigator campus;
    loadDefaultCampus(campus);

    cout << "Welcome to the Intra Campus Navigator!\n";
    cout << "Ask me for the quickest way between any two places.\n";

    int choice = 0;

    do {
        cout << "\n=================================\n";
        cout << "     INTRA CAMPUS NAVIGATOR\n";
        cout << "=================================\n";
        cout << "1. See all locations\n";
        cout << "2. See campus connections\n";
        cout << "3. Find the shortest route\n";
        cout << "4. Add a new location\n";
        cout << "5. Add a new connection\n";
        cout << "6. Search for a location\n";
        cout << "7. Exit\n\n";

        choice = readNumber("What would you like to do? (1-7): ");

        char first[NAME_LEN], second[NAME_LEN];

        switch (choice) {

            case 1:
                campus.displayLocations();
                pause();
                break;

            case 2:
                campus.displayConnections();
                pause();
                break;

            case 3:
                readText("Where are you now? (name or number): ", first, NAME_LEN);
                readText("Where do you want to go? (name or number): ", second, NAME_LEN);
                campus.shortestPath(first, second);
                pause();
                break;

            case 4:
                readText("Name of the new location: ", first, NAME_LEN);
                campus.addLocation(first);
                pause();
                break;

            case 5: {
                readText("First location (name or number): ", first, NAME_LEN);
                readText("Second location (name or number): ", second, NAME_LEN);
                int cost = readNumber("Distance between them: ");
                campus.addEdge(first, second, cost);
                pause();
                break;
            }

            case 6:
                readText("Location to search for (name or number): ", first, NAME_LEN);
                campus.searchLocation(first);
                pause();
                break;

            case 7:
                cout << "\nThanks for using Campus Navigator. Have a great day!\n";
                break;

            default:
                cout << "That's not on the menu. Please pick a number from 1 to 7.\n";
        }

    } while (choice != 7);

    return 0;
}

