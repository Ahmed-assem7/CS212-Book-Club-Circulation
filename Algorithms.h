#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Models.h"

// Assigned to: Member 6 (Sorting & Searching Algorithms)
// TODO: Create Algorithms.cpp to implement at least one course sorting/searching algorithm.
namespace Algorithms {
    // Example: Insertion Sort or Merge Sort on an array of Books by title
    void sortBooksByTitle(Book arr[], int n);

    // Example: Linear Search by author name (prints matches or returns count)
    int searchBooksByAuthor(const Book arr[], int n, const std::string& author);
}

#endif
