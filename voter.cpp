// ===========================================
// Handled by : Teja 
// Module: Voter Operations
// Handles: Voter Registration and Voting
// ===========================================

#include "data_handler.h"
#include "voter.h"
using namespace std;

/**
 * ALGORITHM: registerVoter
 * PURPOSE: Registers a new voter in the system
 * STEPS:
 *   1. Create a new Voter object
 *   2. Auto-generate unique voter ID by incrementing lastVoterID
 *   3. Get voter's name and password as input
 *   4. Set initial voting status to false (not voted)
 *   5. Add voter to voters vector and update voterMap for quick lookup
 *   6. Save updated data to file
 *   7. Display success message with assigned voter ID
 */
void registerVoter() {
    Voter v;
    
    // Generate unique ID and get voter details
    v.id = ++lastVoterID;
    cout << "Enter your name: ";
    getline(cin, v.name);
    cout << "Set your password: ";
    cin >> v.password;
    v.hasVoted = false;
    
    // Store voter data
    voters.push_back(v);
    voterMap[v.id] = &voters.back();
    saveData();
    
    cout << "Registration successful! Your Voter ID is: " << v.id << "\n";
}

/**
 * ALGORITHM: castVote
 * PURPOSE: Allows authenticated voter to cast their vote
 * STEPS:
 *   1. Get voter ID and password as input
 *   2. Search for voter in voters list by ID
 *   3. If voter not found, show error and return
 *   4. Verify password matches stored password
 *   5. Check if voter has already voted
 *   6. Display list of available candidates
 *   7. Get candidate ID to vote for
 *   8. Validate candidate exists
 *   9. Increment candidate's vote count and mark voter as voted
 *   10. Save updated data to file
 */
void castVote() {
    int voterID, candID;
    string pass;

    // Get voter credentials
    cout << "Enter your Voter ID: ";
    cin >> voterID;
    cout << "Enter your password: ";
    cin >> pass;

    // Search for voter by ID using the hash map for O(1) lookup
    auto it = voterMap.find(voterID);
    
    // Validate voter existence
    if (it == voterMap.end()) { 
        cout << "Invalid Voter ID.\n"; 
        cin.ignore(); // Clear newline character
        return; 
    }
    
    // Authenticate voter
    Voter* foundVoter = it->second;
    if (foundVoter->password != pass) {
        cout << "Incorrect password.\n"; 
        cin.ignore(); // Clear newline character
        return; 
    }
    
    // Check voting status
    if (foundVoter->hasVoted) { 
        cout << "You already voted!\n"; 
        cin.ignore(); // Clear newline character
        return; 
    }

    // Display candidates and get vote choice
    cout << "\nList of Candidates:\n";
    cout << "---------------------------------\n";
    if (candidates.empty()) {
        cout << "No candidates available.\n";
        cin.ignore(); // Clear newline character
        return;
    }
    for (auto &c : candidates) {
        cout << "ID: " << c.id << " | Name: " << c.name << "\n";
    }

    cout << "Enter Candidate ID to vote for: ";
    cin >> candID;

    // Search for candidate by ID using the hash map for O(1) lookup
    auto cand_it = candidateMap.find(candID);
    
    // Validate candidate existence
    if (cand_it == candidateMap.end()) { 
        cout << "Invalid Candidate ID.\n"; 
        cin.ignore(); // Clear newline character
        return; 
    }

    // Record the vote
    Candidate* foundCandidate = cand_it->second;
    foundCandidate->votes++;
    foundVoter->hasVoted = true;
    saveData();
    
    cout << "Vote successfully cast for " << foundCandidate->name << "!\n";
    cin.ignore(); // Clear newline character
}

/**
 * ALGORITHM: voterMenu
 * PURPOSE: Provides menu interface for voter operations
 * STEPS:
 *   1. Display voter menu options in loop
 *   2. Get user choice
 *   3. Clear input buffer to prevent issues
 *   4. Execute selected operation:
 *      - View candidates list
 *      - Cast vote
 *      - Return to main menu
 *   5. Handle invalid choices with error message
 */
void voterMenu() {
    int choice;
    
    while (true) {
        // Display menu header
        cout << "\n=================================\n";
        cout << "           VOTER MENU            \n";
        cout << "=================================\n";
        cout << "1. View Candidates\n";
        cout << "2. Vote\n";
        cout << "3. Back to Main Menu\n";
        cout << "Enter your choice: ";
        
        // Get and process user choice
        cin >> choice;
        cin.ignore(); // Clear input buffer

        // Execute selected operation
        switch (choice) {
            case 1: 
                // Display all candidates
                cout << "\nList of Candidates:\n";
                cout << "---------------------------------\n";
                if (candidates.empty()) {
                    cout << "No candidates available.\n";
                } else {
                    for (auto &c : candidates) {
                        cout << "ID: " << c.id << " | Name: " << c.name << "\n";
                    }
                }
                break;
            case 2: 
                castVote(); 
                break;
            case 3: 
                return; // Exit to main menu
            default: 
                cout << "Invalid choice.\n";
        }
    }
}