// ===========================================
// Handled by: E.Sathwik teja 
// Module: Data Handling & File Management
// Handles: Structures, global data, save/load, maps
// ===========================================

#include "data_handler.h"
using namespace std;

// ---------- GLOBAL VARIABLE DEFINITIONS ----------

/**
 * GLOBAL: voters
 * TYPE: vector<Voter>
 * PURPOSE: Primary storage container for all voter records in sequential order
 * USAGE: Used for iteration, display, and sequential operations on voters
 * LIFECYCLE: Persists throughout program execution, loaded from/saved to file
 * DATA FLOW: Memory ↔ File persistence through saveData()/loadData()
 */
vector<Voter> voters;

/**
 * GLOBAL: candidates  
 * TYPE: vector<Candidate>
 * PURPOSE: Primary storage container for all candidate records in sequential order
 * USAGE: Used for iteration, display, and vote counting operations
 * LIFECYCLE: Persists throughout program execution, loaded from/saved to file
 * DATA FLOW: Memory ↔ File persistence through saveData()/loadData()
 */
vector<Candidate> candidates;

/**
 * GLOBAL: voterMap
 * TYPE: unordered_map<int, Voter*>
 * PURPOSE: Hash map for O(1) voter lookup by ID for authentication and updates
 * USAGE: Fast voter authentication, status checks, and real-time updates
 * NOTE: Stores pointers to elements in voters vector for direct memory access
 * DATA INTEGRITY: Must be synchronized with voters vector at all times
 */
unordered_map<int, Voter*> voterMap;

/**
 * GLOBAL: candidateMap
 * TYPE: unordered_map<int, Candidate*>
 * PURPOSE: Hash map for O(1) candidate lookup by ID for voting and management
 * USAGE: Fast vote counting, candidate management, and validation
 * NOTE: Stores pointers to elements in candidates vector for direct memory access
 * DATA INTEGRITY: Must be synchronized with candidates vector at all times
 */
unordered_map<int, Candidate*> candidateMap;

/**
 * GLOBAL: lastVoterID
 * TYPE: int
 * PURPOSE: Tracks the highest assigned voter ID to ensure unique ID generation
 * USAGE: Auto-incremented when registering new voters (pre-increment: ++lastVoterID)
 * INITIAL VALUE: 0 (incremented before first assignment)
 * PERSISTENCE: Maintained across sessions through file data loading
 */
int lastVoterID = 0;

/**
 * GLOBAL: lastCandidateID
 * TYPE: int  
 * PURPOSE: Tracks the highest assigned candidate ID to ensure unique ID generation
 * USAGE: Auto-incremented when adding new candidates (pre-increment: ++lastCandidateID)
 * INITIAL VALUE: 0 (incremented before first assignment)
 * PERSISTENCE: Maintained across sessions through file data loading
 */
int lastCandidateID = 0;

// ---------- FILE OPERATION DEFINITIONS ----------

/**
 * ALGORITHM: saveData
 * PURPOSE: Persists all system data to text files using pipe-delimited format
 * STEPS:
 *   1. Open voters.txt for output (overwrites existing file)
 *   2. For each voter in voters vector:
 *        - Write pipe-delimited record: id|name|password|hasVoted
 *        - Boolean hasVoted stored as 1 (true) or 0 (false)
 *   3. Close voters file
 *   4. Open candidates.txt for output (overwrites existing file)
 *   5. For each candidate in candidates vector:
 *        - Write pipe-delimited record: id|name|votes
 *        - Votes stored as integer count
 *   6. Close candidates file
 * FILE FORMAT EXAMPLE:
 *   voters.txt: "1|John Doe|pass123|0"
 *   candidates.txt: "1|Alice Smith|5"
 * DATA FLOW: Memory (vectors) → Text files (persistent storage)
 * ERROR HANDLING: Basic stream operations (no explicit error checking)
 */
void saveData() {
    // Save voter data to persistent storage
    ofstream vout("voters.txt");
    for (auto &v : voters)
        vout << v.id << "|" << v.name << "|" << v.password << "|" << v.hasVoted << "\n";
    vout.close();

    // Save candidate data to persistent storage
    ofstream coutfile("candidates.txt");
    for (auto &c : candidates)
        coutfile << c.id << "|" << c.name << "|" << c.votes << "\n";
    coutfile.close();
}

/**
 * ALGORITHM: loadData  
 * PURPOSE: Initializes system by loading all data from text files into memory structures
 * STEPS:
 *   1. Clear all existing data structures to prevent stale data accumulation
 *   2. Attempt to open voters.txt for reading
 *   3. For each line in voters file:
 *        - Parse pipe-delimited fields using stringstream
 *        - Convert id string to integer using stoi()
 *        - Store name and password as strings
 *        - Convert hasVoted string to boolean (1=true, 0=false)
 *        - Add voter to voters vector
 *        - Update voterMap with pointer to new voter in vector
 *        - Update lastVoterID to track highest ID for unique generation
 *   4. Close voters file
 *   5. Attempt to open candidates.txt for reading
 *   6. For each line in candidates file:
 *        - Parse pipe-delimited fields using stringstream
 *        - Convert id string to integer using stoi()
 *        - Store name as string
 *        - Convert votes string to integer using stoi()
 *        - Add candidate to candidates vector
 *        - Update candidateMap with pointer to new candidate in vector
 *        - Update lastCandidateID to track highest ID for unique generation
 *   7. Close candidates file
 * ERROR HANDLING: Gracefully handles missing files by starting with empty data
 * DATA FLOW: Text files (persistent storage) → Memory (vectors + maps)
 * SYNCHRONIZATION: Maintains consistency between vectors and maps
 */
void loadData() {
    // Clear all existing data to ensure clean state and prevent memory leaks
    voters.clear();
    candidates.clear();
    voterMap.clear();
    candidateMap.clear();
    lastVoterID = 0;
    lastCandidateID = 0;

    // Pre-allocate memory to prevent pointer invalidation on push_back.
    // Adjust these values based on expected system load.
    voters.reserve(1000);
    candidates.reserve(100);

    // Load voter data from persistent storage
    ifstream vin("voters.txt");
    if (vin.is_open()) {
        string line;
        while (getline(vin, line)) {
            if (line.empty()) continue;
            
            Voter v;
            stringstream ss(line);
            string field;

            // Parse and convert voter fields from pipe-delimited format
            getline(ss, field, '|'); v.id = stoi(field);
            getline(ss, v.name, '|');
            getline(ss, v.password, '|');
            getline(ss, field, '|'); v.hasVoted = (field == "1");

            // Store voter in memory structures and maintain synchronization
            voters.push_back(v);
            voterMap[v.id] = &voters.back(); // Store pointer to actual vector element
            lastVoterID = max(lastVoterID, v.id); // Track highest ID for unique generation
        }
        vin.close();
    }

    // Load candidate data from persistent storage
    ifstream cinfile("candidates.txt");
    if (cinfile.is_open()) {
        string line;
        while (getline(cinfile, line)) {
            if (line.empty()) continue;

            Candidate c;
            stringstream ss(line);
            string field;

            // Parse and convert candidate fields from pipe-delimited format
            getline(ss, field, '|'); c.id = stoi(field);
            getline(ss, c.name, '|');
            getline(ss, field, '|'); c.votes = stoi(field);

            // Store candidate in memory structures and maintain synchronization
            candidates.push_back(c);
            candidateMap[c.id] = &candidates.back(); // Store pointer to actual vector element
            lastCandidateID = max(lastCandidateID, c.id); // Track highest ID for unique generation
        }
        cinfile.close();
    }
}