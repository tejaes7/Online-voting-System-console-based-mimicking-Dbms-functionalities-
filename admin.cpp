// ===========================================
// Handled by: Nandu polishetty 
// Module: Admin Operations
// Handles: Add/Remove Candidates & Voters, Results, Reset Votes
// ===========================================

#include "data_handler.h"
#include "admin.h"
using namespace std;

/**
 * ALGORITHM: adminMenu
 * PURPOSE: Provides administrative interface with password protection and management operations
 * STEPS:
 *   1. Authenticate admin with password verification
 *   2. If authentication fails, return to main menu
 *   3. Display admin menu with 8 management options in continuous loop
 *   4. Process admin selections for various system operations
 *   5. Handle navigation back to main menu
 * INPUT: Admin password and menu selections
 * OUTPUT: Administrative control over voting system operations
 */
void adminMenu() {
    int choice;
    string adminPass;
    
    // Admin authentication
    cout << "\nEnter Admin Password: ";
    cin >> adminPass;
    cin.ignore(); // Clear input buffer

    // Verify admin credentials
    if (adminPass != "admin123") {
        cout << "Incorrect password!\n";
        return; // Return to main menu on authentication failure
    }

    // Admin operations loop
    while (true) {
        // Display admin menu header
        cout << "\n=================================\n";
        cout << "          ADMIN MENU             \n";
        cout << "=================================\n";
        
        // Display administrative options
        cout << "1. Add Candidate\n";
        cout << "2. Remove Candidate\n";
        cout << "3. Remove Voter\n";
        cout << "4. View All Voters\n";
        cout << "5. View All Candidates\n";
        cout << "6. View Results\n";
        cout << "7. Show Winner\n"; 
        cout << "9. Back to Main Menu\n";
        cout << "Enter your choice: ";
        
        // Get and process admin choice
        cin >> choice;
        cin.ignore(); // Clear input buffer

        // Execute selected administrative operation
        switch (choice) {
            case 1: 
                addCandidate(); // Add new candidate to election
                break;
            case 2: 
                removeCandidate(); // Remove candidate from election
                break;
            case 3: 
                removeVoter(); // Remove voter from system
                break;
            case 4:
                // Display all registered voters with voting status
                cout << "\nList of Voters:\n";
                for (auto &v : voters)
                    cout << "ID: " << v.id << " | Name: " << v.name
                         << " | Has Voted: " << (v.hasVoted ? "Yes" : "No") << "\n";
                break;
            case 5: 
                viewAllCandidates(); // Display all candidates
                break;
            case 6:
                // Display current election results
                cout << "\nElection Results:\n";
                for (auto &c : candidates)
                    cout << "ID: " << c.id << " | " << c.name << " | Votes: " << c.votes << "\n";
                break;
            case 7: 
                showWinner(); // Show election winner and runner-up
                break;
            case 8:
                resetAllVotes(); // Reset all votes and voting status
                break;
            case 9: 
                return; // Exit to main menu
            default: 
                cout << "Invalid choice.\n"; // Handle invalid input
        }
    }
}

/**
 * ALGORITHM: addCandidate
 * PURPOSE: Adds a new candidate to the election
 * STEPS:
 *   1. Create new Candidate object
 *   2. Auto-generate unique candidate ID
 *   3. Get candidate name from admin input
 *   4. Initialize vote count to zero
 *   5. Add candidate to candidates vector and update candidateMap
 *   6. Save updated data to persistent storage
 *   7. Confirm successful addition with assigned ID
 * INPUT: Candidate name from admin
 * OUTPUT: New candidate added to election
 */
void addCandidate() {
    Candidate c;
    
    // Generate unique ID and get candidate details
    c.id = ++lastCandidateID;
    cout << "Enter Candidate name: ";
    getline(cin, c.name);
    c.votes = 0; // Initialize vote count
    
    // Store candidate data
    candidates.push_back(c);
    candidateMap[c.id] = &candidates.back();
    saveData(); // Persist changes
    
    cout << "Candidate added successfully! Candidate ID: " << c.id << "\n";
}

/**
 * ALGORITHM: removeCandidate
 * PURPOSE: Removes a candidate from the election
 * STEPS:
 *   1. Get candidate ID to remove from admin
 *   2. Validate candidate exists in system
 *   3. Remove candidate from candidates vector using erase-remove idiom
 *   4. Remove candidate reference from candidateMap
 *   5. Save updated data to persistent storage
 *   6. Confirm successful removal
 * INPUT: Candidate ID to remove
 * OUTPUT: Candidate removed from election
 */
void removeCandidate() {
    int id;
    cout << "Enter Candidate ID to remove: ";
    cin >> id;
    cin.ignore(); // Clear input buffer
    
    // Validate candidate existence
    if (candidateMap.find(id) == candidateMap.end()) {
        cout << "Candidate not found.\n";
        return;
    }
    
    // Remove candidate from vector and map
    candidates.erase(remove_if(candidates.begin(), candidates.end(),
                    [id](const Candidate &c) { return c.id == id; }),
                    candidates.end());
    candidateMap.erase(id);
    saveData(); // Persist changes
    
    cout << "Candidate removed successfully.\n";
}

/**
 * ALGORITHM: removeVoter
 * PURPOSE: Removes a voter from the system
 * STEPS:
 *   1. Get voter ID to remove from admin
 *   2. Validate voter exists in system
 *   3. Remove voter from voters vector using erase-remove idiom
 *   4. Remove voter reference from voterMap
 *   5. Save updated data to persistent storage
 *   6. Confirm successful removal
 * INPUT: Voter ID to remove
 * OUTPUT: Voter removed from system
 */
void removeVoter() {
    int id;
    cout << "Enter Voter ID to remove: ";
    cin >> id;
    cin.ignore(); // Clear input buffer
    
    // Validate voter existence
    if (voterMap.find(id) == voterMap.end()) {
        cout << "Voter not found.\n";
        return;
    }
    
    // Remove voter from vector and map
    voters.erase(remove_if(voters.begin(), voters.end(),
                    [id](const Voter &v) { return v.id == id; }),
                    voters.end());
    voterMap.erase(id);
    saveData(); // Persist changes
    
    cout << "Voter removed successfully.\n";
}

/**
 * ALGORITHM: viewAllCandidates
 * PURPOSE: Displays all candidates currently in the election
 * STEPS:
 *   1. Print section header
 *   2. Iterate through candidates vector
 *   3. Display each candidate's ID and name
 *   4. No data persistence required (read-only operation)
 * INPUT: None
 * OUTPUT: Formatted list of all candidates
 */
void viewAllCandidates() {
    cout << "\nList of Candidates:\n";
    for (auto &c : candidates)
        cout << "ID: " << c.id << " | Name: " << c.name << "\n";
}

/**
 * ALGORITHM: showWinner
 * PURPOSE: Finds and displays the winner and runner-up of the election.
 * STEPS:
 *   1. Handle edge cases: no candidates or only one candidate.
 *   2. Initialize two pointers, 'winner' and 'runnerUp', to nullptr.
 *   3. Iterate through the candidates vector (O(n) complexity).
 *   4. In each iteration, compare the current candidate's votes:
 *      - If votes > winner's votes, the old winner becomes the new runner-up, and the current candidate becomes the new winner.
 *      - Else if votes > runner-up's votes, the current candidate becomes the new runner-up.
 *   5. After the loop, display the winner and runner-up.
 * INPUT: None (uses global candidates vector)
 * OUTPUT: Console display of the election winner and runner-up.
 */
void showWinner() {
    cout << "\n--- Election Winner ---\n";

    if (candidates.size() < 1) {
        cout << "No candidates in the election.\n";
        return;
    }

    if (candidates.size() == 1) {
        cout << "Winner: " << candidates[0].name << " with " << candidates[0].votes << " vote(s).\n";
        cout << "Only one candidate was in the election.\n";
        return;
    }

    Candidate *winner = nullptr;
    Candidate *runnerUp = nullptr;

    for (auto &candidate : candidates) {
        if (winner == nullptr || candidate.votes > winner->votes) {
            runnerUp = winner; // Old winner is now runner-up
            winner = &candidate;
        } else if (runnerUp == nullptr || candidate.votes > runnerUp->votes) {
            runnerUp = &candidate;
        }
    }

    if (winner != nullptr) {
        cout << "Winner: " << winner->name << " with " << winner->votes << " vote(s).\n";
    }
    if (runnerUp != nullptr) {
        cout << "Runner-up: " << runnerUp->name << " with " << runnerUp->votes << " vote(s).\n";
    }
}

/**
 * ALGORITHM: resetAllVotes
 * PURPOSE: Resets the entire election by clearing all votes and voting status
 * STEPS:
 *   1. Request confirmation from admin due to destructive nature
 *   2. If confirmed, reset all candidate votes to zero
 *   3. Reset all voters' voting status to false
 *   4. Save reset state to persistent storage
 *   5. Confirm successful reset or cancellation
 * INPUT: Admin confirmation (y/n)
 * OUTPUT: Election reset to initial state
 */
void resetAllVotes() {
    char confirm;
    
    // Get confirmation for destructive operation
    cout << "\nThis will reset ALL votes and voting status. Continue? (y/n): ";
    cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        // Reset all candidate votes
        for (auto &c : candidates) 
            c.votes = 0;
        
        // Reset all voter status
        for (auto &v : voters) 
            v.hasVoted = false;
        
        saveData(); // Persist reset state
        cout << "All votes reset successfully!\n";
    } else {
        cout << "Cancelled.\n"; // Operation aborted
    }
}