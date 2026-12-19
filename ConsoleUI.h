#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include <iostream>
#include <iomanip>
#include <string>
#include "AirspaceSystem.h"
#include "Flight.h"
#include "LinkedList.h"

class ConsoleUI {
private:
    AirspaceSystem& system;

    int readInt(const std::string& prompt, int minVal, int maxVal) {
        int val;
        while (true) {
            std::cout << prompt;
            if (!(std::cin >> val)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "Invalid input. Please enter a number.\n";
                continue;
            }
            std::cin.ignore(1000, '\n');
            if (val < minVal || val > maxVal) {
                std::cout << "Enter a number between " << minVal << " and " << maxVal << ".\n";
                continue;
            }
            return val;
        }
    }

    std::string readText(const std::string& prompt) {
        std::string s;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, s);
            if (!s.empty() && s.find_first_not_of(" \t") != std::string::npos) {
                return s;
            }
            std::cout << "This field cannot be empty.\n";
        }
    }

    void pause() {
        std::cout << "\nPress Enter to continue...";
        std::string dummy;
        std::getline(std::cin, dummy);
    }

    std::string priorityText(int p) {
        if (p == 1) return "Emergency";
        if (p == 2) return "High";
        if (p == 3) return "Normal";
        return "Unknown";
    }

    std::string sortText(int sortOption) {
        switch (sortOption) {
            case SORT_BY_ALTITUDE: return "Altitude";
            case SORT_BY_ETA: return "ETA";
            case SORT_BY_SPEED: return "Speed";
            case SORT_BY_PRIORITY: return "Priority";
            default: return "Flight ID";
        }
    }

    int countAlerts() {
        int count = 0;
        for (Node<CollisionAlert>* cur = system.getAlerts().getHead(); cur != nullptr; cur = cur->next) {
            count++;
        }
        return count;
    }

    void printHeader() {
        std::cout << "\n=========================================\n";
        std::cout << "        STRATOS AIR TRAFFIC CONTROL\n";
        std::cout << "=========================================\n";
        std::cout << "Flights: " << system.getFlightCount() << " | Alerts: " << countAlerts() << "\n";
        std::cout << "-----------------------------------------\n";
    }

    void printMenu() {
        std::cout << "1. Add Flight\n";
        std::cout << "2. Remove Flight\n";
        std::cout << "3. Search Flight\n";
        std::cout << "4. Update Flight Altitude\n";
        std::cout << "5. Display Flights Table\n";
        std::cout << "6. Display Radar\n";
        std::cout << "7. Collision Alerts\n";
        std::cout << "8. Next Landing\n";
        std::cout << "0. Exit\n";
        std::cout << "-----------------------------------------\n";
    }

    void displayFlightsTable(int sortOption) {
        LinkedList<Flight> flights;
        system.getSortedFlights(sortOption, flights);

        std::cout << "\nFlights sorted by " << sortText(sortOption) << ":\n";
        if (flights.getHead() == nullptr) {
            std::cout << "No flights available.\n";
            return;
        }

        std::cout << std::left
                  << std::setw(8) << "ID"
                  << std::setw(12) << "Airline"
                  << std::setw(6) << "From"
                  << std::setw(6) << "To"
                  << std::setw(4) << "X"
                  << std::setw(4) << "Y"
                  << std::setw(8) << "Alt"
                  << std::setw(6) << "Spd"
                  << std::setw(6) << "ETA"
                  << std::setw(11) << "Priority"
                  << std::setw(5) << "Alert"
                  << "\n";
        std::cout << "----------------------------------------------------------------------------\n";

        for (Node<Flight>* cur = flights.getHead(); cur != nullptr; cur = cur->next) {
            Flight f = cur->data;
            std::string flag = system.isFlightInAlert(f.flightId) ? "[!]" : "OK";
            std::cout << std::left
                      << std::setw(8) << f.flightId
                      << std::setw(12) << f.airline
                      << std::setw(6) << f.origin
                      << std::setw(6) << f.destination
                      << std::setw(4) << f.x
                      << std::setw(4) << f.y
                      << std::setw(8) << f.altitude
                      << std::setw(6) << f.speed
                      << std::setw(6) << f.eta
                      << std::setw(11) << priorityText(f.priority)
                      << std::setw(5) << flag
                      << "\n";
        }
    }

    void displayRadar() {
        std::cout << "\nRadar view is not implemented yet.\n";
    }

    void handleAddFlight() {
        std::cout << "\n--- Add Flight ---\n";
        std::string id = readText("Flight ID: ");
        if (system.searchFlight(id) != nullptr) {
            std::cout << "Flight ID already exists.\n";
            return;
        }

        std::string airline = readText("Airline: ");
        std::string origin = readText("Origin: ");
        std::string dest = readText("Destination: ");
        int x = readInt("X (0-19): ", 0, 19);
        int y = readInt("Y (0-19): ", 0, 19);
        int alt = readInt("Altitude (0-60000): ", 0, 60000);
        int speed = readInt("Speed (100-1200): ", 100, 1200);
        int eta = readInt("ETA in minutes (1-1440): ", 1, 1440);
        int prio = readInt("Priority (1=Emergency, 2=High, 3=Normal): ", 1, 3);

        Flight f(id, airline, origin, dest, x, y, alt, speed, eta, prio);
        if (system.addFlight(f)) {
            std::cout << "Flight added successfully.\n";
            if (system.isFlightInAlert(id)) {
                std::cout << "Warning: collision alert detected for " << id << ".\n";
            }
        } else {
            std::cout << "Could not add flight.\n";
        }
    }

    void handleSearchFlight() {
        std::cout << "\n--- Search Flight ---\n";
        std::string id = readText("Enter Flight ID: ");
        Flight* f = system.searchFlight(id);
        if (f == nullptr) {
            std::cout << "Flight not found.\n";
            return;
        }

        std::cout << "ID: " << f->flightId << "\n";
        std::cout << "Airline: " << f->airline << "\n";
        std::cout << "Route: " << f->origin << " -> " << f->destination << "\n";
        std::cout << "Position: (" << f->x << ", " << f->y << ")\n";
        std::cout << "Altitude: " << f->altitude << " ft\n";
        std::cout << "Speed: " << f->speed << "\n";
        std::cout << "ETA: " << f->eta << " min\n";
        std::cout << "Priority: " << priorityText(f->priority) << "\n";
        std::cout << "Status: " << (system.isFlightInAlert(f->flightId) ? "In Alert" : "Clear") << "\n";
    }

    void handleRemoveFlight() {
        std::cout << "\n--- Remove Flight ---\n";
        std::string id = readText("Enter Flight ID: ");
        if (system.removeFlight(id)) {
            std::cout << "Flight removed.\n";
        } else {
            std::cout << "Flight not found.\n";
        }
    }

    void handleUpdateAltitude() {
        std::cout << "\n--- Update Altitude ---\n";
        std::string id = readText("Enter Flight ID: ");
        Flight* f = system.searchFlight(id);
        if (f == nullptr) {
            std::cout << "Flight not found.\n";
            return;
        }

        std::cout << "Current altitude: " << f->altitude << " ft\n";
        int newAlt = readInt("New altitude (0-60000): ", 0, 60000);
        if (system.updateAltitude(id, newAlt)) {
            std::cout << "Altitude updated.\n";
            if (system.isFlightInAlert(id)) {
                std::cout << "Warning: flight is now in a collision alert.\n";
            }
        } else {
            std::cout << "Failed to update altitude.\n";
        }
    }

    void handleAlerts() {
        std::cout << "\n--- Collision Alerts ---\n";
        LinkedList<CollisionAlert>& alerts = system.getAlerts();
        if (alerts.getHead() == nullptr) {
            std::cout << "No active alerts.\n";
            return;
        }

        std::cout << std::left
                  << std::setw(10) << "Flight A"
                  << std::setw(10) << "Flight B"
                  << std::setw(10) << "Diff(ft)"
                  << "Suggested Fix\n";
        std::cout << "------------------------------------------------------------\n";

        for (Node<CollisionAlert>* cur = alerts.getHead(); cur != nullptr; cur = cur->next) {
            CollisionAlert a = cur->data;
            std::cout << std::left
                      << std::setw(10) << a.flightA
                      << std::setw(10) << a.flightB
                      << std::setw(10) << a.verticalDiff
                      << a.fix << "\n";
        }

        int choice = readInt("\nResolve conflicts now? (1=Yes, 0=No): ", 0, 1);
        if (choice == 1) {
            int changes = system.resolveConflicts();
            std::cout << "Done. Altitude changes made: " << changes << "\n";
        }
    }

    void handleNextLanding() {
        std::cout << "\n--- Next Landing ---\n";
        Flight landed;
        if (!system.processNextLanding(landed)) {
            std::cout << "No flights waiting to land.\n";
            return;
        }

        std::cout << "Landing cleared for: " << landed.flightId << "\n";
        std::cout << "Airline: " << landed.airline << "\n";
        std::cout << "Route: " << landed.origin << " -> " << landed.destination << "\n";
        std::cout << "Priority: " << priorityText(landed.priority) << "\n";
        std::cout << "ETA: " << landed.eta << " min\n";
    }

public:
    ConsoleUI(AirspaceSystem& sys) : system(sys) {}

    void run() {
        while (true) {
            printHeader();
            printMenu();
            int choice = readInt("Choose an option: ", 0, 8);

            if (choice == 0) {
                std::cout << "Goodbye.\n";
                break;
            }

            switch (choice) {
                case 1: handleAddFlight(); break;
                case 2: handleRemoveFlight(); break;
                case 3: handleSearchFlight(); break;
                case 4: handleUpdateAltitude(); break;
                case 5: {
                    std::cout << "\nSort by:\n";
                    std::cout << "1. Flight ID\n";
                    std::cout << "2. Altitude\n";
                    std::cout << "3. ETA\n";
                    std::cout << "4. Speed\n";
                    std::cout << "5. Priority\n";
                    int sortOption = readInt("Choose sort option: ", 1, 5);
                    displayFlightsTable(sortOption);
                    break;
                }
                case 6: displayRadar(); break;
                case 7: handleAlerts(); break;
                case 8: handleNextLanding(); break;
            }

            pause();
        }
    }
};

#endif
