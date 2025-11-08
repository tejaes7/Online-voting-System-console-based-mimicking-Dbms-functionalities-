// ===========================================
// Handled by: M. Vineeth kumar reddy 
// Module: Main Menu & Integration
// Handles: Displaying Menus, Navigation & Integration
// ===========================================

#include "data_handler.h"
#include "admin.h"
#include "voter.h"
using namespace std;

// Function declaration
void showMainMenu();

/**
 * ALGORITHM: main
 * PURPOSE: Entry point of the Online Voting System - manages program lifecycle and navigation
 * STEPS:
 *   1. Initialize system by loading existing data from files
 *   2. Enter infinite loop to display main menu until user exits
 *   3. Clear screen for clean interface (OS-specific command)
 *   4. Display main menu options
 *   5. Get user choice and clear input buffer
 *   6. Process user selection:
 *      - Option 1: Admin login and menu (password protected)
 *      - Option 2: Voter operations menu (view candidates & vote)
 *      - Option 3: New voter registration
 *      - Option 4: Save data and exit program safely
 *   7. Handle invalid choices with error message
 *   8. Pause for user confirmation before next iteration
 * INPUT: User menu selections and navigation inputs
 * OUTPUT: Full voting system functionality with data persistence
 */
int main() {
    // Initialize system by loading existing data from files
    loadData();
    
    int choice;
    // Main program loop - runs until user chooses to exit
    while (true) {
        // Clear console for clean interface (cross-platform compatibility)
        #ifdef _WIN32
            system("cls");  // Windows clear screen command
        #else
            system("clear"); // Linux/macOS clear screen command
        #endif

        // Display main menu and get user choice
        showMainMenu();
        cin >> choice;
        cin.ignore(); // Clear newline character from input buffer

        // Process user selection based on menu choice
        switch (choice) {
            case 1: 
                adminMenu(); // Navigate to admin authentication and operations
                break;
            case 2: 
                voterMenu(); // Navigate to voter operations menu
                break;
            case 3: 
                registerVoter(); // Execute new voter registration process
                break;
            case 4: 
                cout << "Saving & Exiting...\n"; 
                saveData(); // Persist all data to files before exit
                return 0;   // Exit program successfully with return code 0
            default: 
                cout << "Invalid choice.\n"; // Handle invalid input
        }
        
        // Pause for user to read output before continuing to next iteration
        cout << "\nPress Enter to continue...";
        cin.get(); // Wait for user input before clearing screen
    }
}

/**
 * ALGORITHM: showMainMenu  
 * PURPOSE: Display the main navigation interface for the voting system
 * STEPS:
 *   1. Print decorative header with system title and emoji
 *   2. Display four main navigation options:
 *      - Admin Login (restricted access for system management)
 *      - Voter Menu (voting operations for registered voters)
 *      - Voter Registration (new account creation for voters)
 *      - Exit System (safe shutdown with data preservation)
 *   3. Prompt user for menu selection input
 * INPUT: None
 * OUTPUT: Formatted menu display to console with user prompt
 */
void showMainMenu() {
    // Display system header with visual separation
    cout << "=================================\n";
    cout << "       ONLINE VOTING SYSTEM       \n";
    cout << "=================================\n";
    
    // Display navigation options with clear numbering
    cout << "1. Admin Login\n";
    cout << "2. Voter Menu\n"; 
    cout << "3. Register as Voter\n";
    cout << "4. Exit\n";
    
    // Prompt for user input
    cout << "Enter your choice: ";
}