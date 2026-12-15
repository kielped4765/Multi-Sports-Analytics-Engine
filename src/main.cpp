#include "RosterManager.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

    // Prints a single player's core fields in one line for easy console inspection.
    void printPlayer(const Player& player) {
        std::cout << " - " << player.name
                  << " | #" << player.jerseyNumber
                  << " | " << player.position
                  << " | $" << player.salary
                  << " | " << player.rosterStatus
                  << " | " << player.team
                  << " ( " << player.league << ")\n";
    }
}

int main() {
    RosterManager manager;
    std::vector<std::string> errors;

    // Load multiple league CSV files into a single shared roster manager.
    const std::vector<std::string> csvFiles = {
        "data/st_louis_city_sc_2026_roster.csv",
        "data/st_louis_cardinals_2026_roster.csv",
        "data/chicago_bears_2026_roster.csv",
        "data/st_louis_blues_2026_27_roster.csv"
    };

    for (const std::string& file : csvFiles) {
        if (!manager.loadFromCsv(file, errors)) {
            std::cout << "[Warn] Could not open file: " << file << "\n";
        }
    }

    // Report aggregate roster size and total payroll after ingestion
    std::cout << "Total players loaded: " << manager.playerCount() << "\n";
    std::cout << "Combined roster salary: $" << manager.totalSalary() << "\n\n";

    // Verify duplicate rejection when both name and team match an existing entry. 
    Player candidate{
        "Jordan Vance", 10, "Forward", 1250000, "Active", "MLS", "St. Louis City SC"
    };

    std::string statusMsg;
    if (manager.addPlayer(candidate, statusMsg)) {
        std::cout << "[Added] " << candidate.name << " (" << candidate.team << ")\n";
    }

    if (!manager.addPlayer(candidate, statusMsg)) {
        std::cout << "[Duplicate Rejected] " << candidate.name << " -> " << statusMsg << "\n";
    }

    // Verify the same player name is allowed when assigned to a different team
    Player sameNameDifferentTeam = candidate;
    sameNameDifferentTeam.team = "Chicago Bears";
    sameNameDifferentTeam.league = "NFL";

    if (manager.addPlayer(sameNameDifferentTeam, statusMsg)) {
        std::cout << "[Different Team Allowed] " << sameNameDifferentTeam.name
                  << " (" << sameNameDifferentTeam.team << ")\n\n";
    }

    // Exercise single-player lookup for both an expected hit and an expected miss.
    const auto found = manager.findPlayersByName("Roman Burki");
    std::cout << "--- Lookup by Name: 'Roman Burki' ---\n";

    if (found.has_value()) {
        printPlayer(*found);
    }  else {
        std::cout << " Not found\n";
    }

    const auto missing = manager.findPlayersByName("Unknown Player");
    std::cout << "--- Lookup by Name: 'Unkown Player' ---\n";
    std::cout << (missing.has_value()
                    ? " Found\n"
                    : " Not found (std::nullopt)\n\n");

    // Exercise team, league, and multi-criteria filtering methods.
    const auto bluesRoster = manager.getPlayersByTeam("St. Louis Blues");
    std::cout << "--- St. Louis Count: " << bluesRoster.size() << " ---\n";

    for (std::size_t i = 0; i < bluesRoster.size() && i < 3; ++i) {
        printPlayer(bluesRoster[i]);
    }

    const auto mlbRoster = manager.getPlayersByLeague("MLB");
    std::cout << "\n--- MLB Players Count: " << mlbRoster.size() << " ---\n";

    const auto filtered = manager.findPlayers("", "Chicago Bears", "NFL");
    std::cout << "--- Filter (name='', team='Chicago Bears', league='NFL'): "
              << filtered.size() << " matches ---\n\n";

    // Surface any parse or duplicate errors collected during loading.
    if (!errors.empty()) {
        std::cout << "--- Collected Errors (" << errors.size() << ") ---\n";

        for (const std::string& err : errors) {
            std::cout << " * " << err << "\n";
        }
    }

    return 0;
}