#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

const int MAX = 100;

std::vector<std::string> cities;
int roads[MAX][MAX];
double budgetMatrix[MAX][MAX];

void saveCitiesToFile();
void saveRoadsToFile();
int findCityIndex(const std::string &name);
void displayMenu();
void addCity();
void addRoad();
void addBudget();
void editCity();
void searchCity();
void displayCities();
void displayRoadMatrix();
void displayFullData();
void initializeDefaultCities();

bool isNumber(const std::string &text) {
    if (text.empty()) return false;
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int findCityIndex(const std::string &name) {
    std::string lowered = name;
    std::transform(lowered.begin(), lowered.end(), lowered.begin(), ::tolower);
    for (size_t i = 0; i < cities.size(); ++i) {
        std::string stored = cities[i];
        std::transform(stored.begin(), stored.end(), stored.begin(), ::tolower);
        if (stored == lowered) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void saveCitiesToFile() {
    std::ofstream outfile("cities.txt");
    if (!outfile.is_open()) {
        std::cout << "Error: Cannot open cities.txt for writing." << std::endl;
        return;
    }
    outfile << "Index\tCity_Name\n";
    for (size_t i = 0; i < cities.size(); ++i) {
        outfile << (i + 1) << "\t" << cities[i] << "\n";
    }
    outfile.close();
}

void saveRoadsToFile() {
    std::ofstream outfile("roads.txt");
    if (!outfile.is_open()) {
        std::cout << "Error: Cannot open roads.txt for writing." << std::endl;
        return;
    }
    outfile << "Nbr\tRoad\tBudget\n";
    int count = 1;
    for (int i = 0; i < static_cast<int>(cities.size()); ++i) {
        for (int j = i + 1; j < static_cast<int>(cities.size()); ++j) {
            if (roads[i][j] == 1) {
                outfile << count << "\t" << cities[i] << "-" << cities[j] << "\t" << budgetMatrix[i][j] << "\n";
                ++count;
            }
        }
    }
    outfile.close();
}

void addCity() {
    std::cout << "Enter number of cities to add: ";
    int count;
    if (!(std::cin >> count) || count <= 0) {
        std::cout << "Invalid number. Please enter a positive integer." << std::endl;
        clearInput();
        return;
    }
    clearInput();

    for (int i = 0; i < count; ++i) {
        std::string name;
        std::cout << "Enter city name: ";
        std::getline(std::cin, name);
        while (name.empty()) {
            std::cout << "City name cannot be empty. Enter city name: ";
            std::getline(std::cin, name);
        }

        if (findCityIndex(name) != -1) {
            std::cout << "City already exists and cannot be added again." << std::endl;
            --i;
            continue;
        }

        if (static_cast<int>(cities.size()) >= MAX) {
            std::cout << "Maximum city limit reached. Cannot add more." << std::endl;
            break;
        }
        cities.push_back(name);
        std::cout << "City added with index " << cities.size() << "." << std::endl;
    }

    saveCitiesToFile();
    saveRoadsToFile();
}

void addRoad() {
    if (cities.size() < 2) {
        std::cout << "At least two cities are required to add a road." << std::endl;
        return;
    }

    std::string cityA, cityB;
    std::cout << "Enter first city name: ";
    clearInput();
    std::getline(std::cin, cityA);
    std::cout << "Enter second city name: ";
    std::getline(std::cin, cityB);

    if (cityA.empty() || cityB.empty()) {
        std::cout << "City names cannot be empty." << std::endl;
        return;
    }

    int indexA = findCityIndex(cityA);
    int indexB = findCityIndex(cityB);

    if (indexA == -1 || indexB == -1) {
        std::cout << "One or both cities do not exist." << std::endl;
        return;
    }
    if (indexA == indexB) {
        std::cout << "Cannot connect a city to itself." << std::endl;
        return;
    }
    if (roads[indexA][indexB] == 1) {
        std::cout << "Road already exists between these cities." << std::endl;
        return;
    }

    roads[indexA][indexB] = 1;
    roads[indexB][indexA] = 1;
    std::cout << "Road added between " << cities[indexA] << " and " << cities[indexB] << "." << std::endl;

    saveCitiesToFile();
    saveRoadsToFile();
}

void addBudget() {
    if (cities.size() < 2) {
        std::cout << "At least two cities are required to add a budget." << std::endl;
        return;
    }

    std::string cityA, cityB;
    double value;

    std::cout << "Enter first city name: ";
    clearInput();
    std::getline(std::cin, cityA);
    std::cout << "Enter second city name: ";
    std::getline(std::cin, cityB);

    if (cityA.empty() || cityB.empty()) {
        std::cout << "City names cannot be empty." << std::endl;
        return;
    }

    int indexA = findCityIndex(cityA);
    int indexB = findCityIndex(cityB);

    if (indexA == -1 || indexB == -1) {
        std::cout << "One or both cities do not exist." << std::endl;
        return;
    }
    if (indexA == indexB) {
        std::cout << "Cannot add budget for a self-connection." << std::endl;
        return;
    }
    if (roads[indexA][indexB] != 1) {
        std::cout << "Road does not exist between these cities. Add the road first." << std::endl;
        return;
    }

    std::cout << "Enter budget value: ";
    if (!(std::cin >> value) || value <= 0.0) {
        std::cout << "Invalid budget. Budget must be a number greater than 0." << std::endl;
        clearInput();
        return;
    }
    clearInput();

    budgetMatrix[indexA][indexB] = value;
    budgetMatrix[indexB][indexA] = value;
    std::cout << "Budget updated for road " << cities[indexA] << "-" << cities[indexB] << "." << std::endl;

    saveCitiesToFile();
    saveRoadsToFile();
}

void editCity() {
    if (cities.empty()) {
        std::cout << "No cities available to edit." << std::endl;
        return;
    }

    std::cout << "Enter city index to edit: ";
    int index;
    if (!(std::cin >> index) || index <= 0 || index > static_cast<int>(cities.size())) {
        std::cout << "Invalid index. Please enter a valid city index." << std::endl;
        clearInput();
        return;
    }
    clearInput();

    std::string newName;
    std::cout << "Enter new city name: ";
    std::getline(std::cin, newName);

    if (newName.empty()) {
        std::cout << "City name cannot be empty." << std::endl;
        return;
    }
    int existingIndex = findCityIndex(newName);
    if (existingIndex != -1 && existingIndex != index - 1) {
        std::cout << "Another city with this name already exists." << std::endl;
        return;
    }

    cities[index - 1] = newName;
    std::cout << "City updated successfully." << std::endl;

    saveCitiesToFile();
    saveRoadsToFile();
}

void searchCity() {
    if (cities.empty()) {
        std::cout << "No cities available to search." << std::endl;
        return;
    }

    std::cout << "Enter city index to search: ";
    int index;
    if (!(std::cin >> index) || index <= 0 || index > static_cast<int>(cities.size())) {
        std::cout << "Invalid index. Please enter a valid city index." << std::endl;
        clearInput();
        return;
    }
    std::cout << "City found: " << cities[index - 1] << std::endl;
    clearInput();
}

void displayCities() {
    std::cout << "Cities:" << std::endl;
    for (size_t i = 0; i < cities.size(); ++i) {
        std::cout << (i + 1) << ". " << cities[i] << std::endl;
    }
}

void displayRoadMatrix() {
    std::cout << "Road adjacency matrix:" << std::endl;
    int n = static_cast<int>(cities.size());
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << roads[i][j];
            if (j < n - 1) std::cout << " ";
        }
        std::cout << std::endl;
    }
}

void displayFullData() {
    displayCities();
    std::cout << std::endl;
    displayRoadMatrix();
    std::cout << std::endl;
    std::cout << "Budget adjacency matrix:" << std::endl;
    int n = static_cast<int>(cities.size());
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cout << budgetMatrix[i][j];
            if (j < n - 1) std::cout << " ";
        }
        std::cout << std::endl;
    }
}

void displayMenu() {
    std::cout << "\n1. Add new city(ies)" << std::endl;
    std::cout << "2. Add roads between cities" << std::endl;
    std::cout << "3. Add the budget for roads" << std::endl;
    std::cout << "4. Edit city" << std::endl;
    std::cout << "5. Search for a city using its index" << std::endl;
    std::cout << "6. Display cities" << std::endl;
    std::cout << "7. Display roads" << std::endl;
    std::cout << "8. Display recorded data on console" << std::endl;
    std::cout << "9. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

void initializeDefaultCities() {
    std::vector<std::string> defaultCities = {
        "Kigali", "Huye", "Muhanga", "Musanze", "Nyagatare", "Rubavu", "Rusizi"
    };
    for (const auto &city : defaultCities) {
        if (findCityIndex(city) == -1) {
            cities.push_back(city);
        }
    }
    for (int i = 0; i < MAX; ++i) {
        for (int j = 0; j < MAX; ++j) {
            roads[i][j] = 0;
            budgetMatrix[i][j] = 0.0;
        }
    }
}

int main() {
    initializeDefaultCities();
    saveCitiesToFile();
    saveRoadsToFile();

    int choice = 0;
    do {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number between 1 and 9." << std::endl;
            clearInput();
            continue;
        }

        switch (choice) {
            case 1:
                addCity();
                break;
            case 2:
                addRoad();
                break;
            case 3:
                addBudget();
                break;
            case 4:
                editCity();
                break;
            case 5:
                searchCity();
                break;
            case 6:
                displayCities();
                break;
            case 7:
                displayRoadMatrix();
                break;
            case 8:
                displayFullData();
                break;
            case 9:
                std::cout << "Exiting program. Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please select a number between 1 and 9." << std::endl;
        }
    } while (choice != 9);

    return 0;
}
