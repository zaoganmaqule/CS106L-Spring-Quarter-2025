/*
 * CS106L Assignment 2: Marriage Pact
 * Created by Haven Whitney with modifications by Fabio Ibanez & Jacob Roberts-Baca.
 *
 * Welcome to Assignment 2 of CS106L! Please complete each STUDENT TODO
 * in this file. You do not need to modify any other files.
 *
 */

#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <sstream>
#include <unordered_set>

std::string kYourName = "Dion Morris"; // Don't forget to change this!

/**
 * Takes in a file name and returns a set containing all of the applicant names as a set.
 *
 * @param filename  The name of the file to read.
 *                  Each line of the file will be a single applicant's name.
 * @returns         A set of all applicant names read from the file.
 *
 * @remark Feel free to change the return type of this function (and the function
 * below it) to use a `std::unordered_set` instead. If you do so, make sure
 * to also change the corresponding functions in `utils.h`.
 */
std::set<std::string> get_applicants(std::string filename) {
  // STUDENT TODO: Implement this function.
  std::set<std::string> result;
  std::ifstream ifs(filename);
  std::string line;

  if (ifs.is_open()) {

    while (getline(ifs, line)) {
      result.insert(line);
    }

    ifs.close();
  }
  return result;
}

std::string get_InitialName(std::string name) {
  std::string first_Name, last_Name;
  std::istringstream iss(name);
  std::string result = "";

  if (iss >> first_Name >> last_Name) {
      result += first_Name[0];
      result += last_Name[0];
  }

  return result;

}

/**
 * Takes in a set of student names by reference and returns a queue of names
 * that match the given student name.
 *
 * @param name      The returned queue of names should have the same initials as this name.
 * @param students  The set of student names.
 * @return          A queue containing pointers to each matching name.
 */
std::queue<const std::string*> find_matches(std::string name, std::set<std::string>& students) {
  // STUDENT TODO: Implement this function.
  std::queue<const std::string*> result;

  for (auto& s : students) {
    if (get_InitialName(name) == get_InitialName(s)) {
      result.push(&s);
     }
  }

  return result;
}

/**
 * Takes in a queue of pointers to possible matches and determines the one true match!
 *
 * You can implement this function however you'd like, but try to do something a bit
 * more complicated than a simple `pop()`.
 *
 * @param matches The queue of possible matches.
 * @return        Your magical one true love.
 *                Will return "NO MATCHES FOUND." if `matches` is empty.
 */
std::string get_match(std::queue<const std::string*>& matches) {
  // STUDENT TODO: Implement this function.
  if (matches.empty()) return "NO MATCHES FOUND.";

  std::vector<const std::string*> candidates;

  while (!matches.empty()) {
    candidates.push_back(matches.front());
    matches.pop();
  }
  
  srand(static_cast<unsigned>(time(nullptr)));
  int index = rand() % candidates.size();

  return *candidates[index];

}

/* #### Please don't remove this line! #### */
#include "autograder/utils.hpp"
