// ===========================================
// Module: Data Handling & File Management
// Handles: Structures, global data, save/load, maps
// ===========================================

#ifndef DATA_HANDLER_H
#define DATA_HANDLER_H

#include <bits/stdc++.h>
using namespace std;

// ---------- DATA STRUCTURES ----------

/**
 * STRUCT: Voter
 * PURPOSE: Represents a voter in the voting system
 */
struct Voter {
    int id;
    string name;
    string password;
    bool hasVoted;
};

/**
 * STRUCT: Candidate  
 * PURPOSE: Represents a candidate in the election
 */
struct Candidate {
    int id;
    string name;
    int votes;  // Fixed: lowercase 'votes' to match usage
};

// ---------- EXTERNAL DECLARATIONS ----------
extern vector<Voter> voters;
extern vector<Candidate> candidates;
extern unordered_map<int, Voter*> voterMap;
extern unordered_map<int, Candidate*> candidateMap;
extern int lastVoterID;
extern int lastCandidateID;

// ---------- FUNCTION DECLARATIONS ----------
void saveData();
void loadData();

#endif