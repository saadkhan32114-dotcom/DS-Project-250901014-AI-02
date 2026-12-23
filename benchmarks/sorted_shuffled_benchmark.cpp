
#include "../src/unsorted_array.hpp"
#include "../src/sorted_array.hpp"
#include "../src/avl_tree.hpp"

#include <iostream>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <random>

using namespace std;
using namespace chrono;

const int N = 10000;

struct BenchmarkResult
{
    const char* structure;
    const char* order;
    long long insertionTime;
    long long searchTime;
    int found;
};

template <typename Store>
BenchmarkResult runBenchmark(
    Store& store,
    EmergencyRecord* records,
    const char* structureName,
    const char* orderName)
{
    // Measure insertion only
    auto insertStart = high_resolution_clock::now();

    for (int i = 0; i < N; i++)
        store.insert(records[i]);

    auto insertEnd = high_resolution_clock::now();

    long long insertionTime =
        duration_cast<microseconds>(insertEnd - insertStart).count();

    // Measure search only, using the same IDs in both experiments
    int found = 0;

    auto searchStart = high_resolution_clock::now();

    for (int id = 1; id <= N; id++)
    {
        if (store.find(id) != nullptr)
            found++;
    }

    auto searchEnd = high_resolution_clock::now();

    long long searchTime =
        duration_cast<microseconds>(searchEnd - searchStart).count();

    return {
        structureName,
        orderName,
        insertionTime,
        searchTime,
        found
    };
}

int main()
{
    EmergencyRecord* sortedRecords = new EmergencyRecord[N];
    EmergencyRecord* shuffledRecords = new EmergencyRecord[N];

    // Generate records with IDs from 1 to N
    for (int i = 0; i < N; i++)
    {
        sortedRecords[i].recordID = i + 1;
        shuffledRecords[i].recordID = i + 1;
    }

    // Shuffle the same IDs using a fixed seed
    mt19937 generator(42);
    shuffle(
        shuffledRecords,
        shuffledRecords + N,
        generator
    );

    BenchmarkResult results[6];

    // Sorted order experiments
    UnsortedArray unsortedSorted;
    SortedArray sortedSorted;
    AVLTree avlSorted;

    results[0] = runBenchmark(
        unsortedSorted, sortedRecords,
        "Unsorted Array", "Sorted"
    );

    results[1] = runBenchmark(
        sortedSorted, sortedRecords,
        "Sorted Array", "Sorted"
    );

    results[2] = runBenchmark(
        avlSorted, sortedRecords,
        "AVL Tree", "Sorted"
    );

    // Shuffled order experiments
    UnsortedArray unsortedShuffled;
    SortedArray sortedShuffled;
    AVLTree avlShuffled;

    results[3] = runBenchmark(
        unsortedShuffled, shuffledRecords,
        "Unsorted Array", "Shuffled"
    );

    results[4] = runBenchmark(
        sortedShuffled, shuffledRecords,
        "Sorted Array", "Shuffled"
    );

    results[5] = runBenchmark(
        avlShuffled, shuffledRecords,
        "AVL Tree", "Shuffled"
    );

    // Export actual measurements to CSV
    ofstream file("benchmarks/sorted_shuffled_results.csv");

    if (!file.is_open())
    {
        cerr << "Error: Could not create CSV file.\n";
        delete[] sortedRecords;
        delete[] shuffledRecords;
        return 1;
    }

    file << "Structure,Order,Records,Insertion_us,Search_us,Found\n";

    cout << "\nSORTED VS SHUFFLED BENCHMARK\n";
    cout << "Records: " << N << "\n\n";

    for (int i = 0; i < 6; i++)
    {
        file << results[i].structure << ","
             << results[i].order << ","
             << N << ","
             << results[i].insertionTime << ","
             << results[i].searchTime << ","
             << results[i].found << "\n";

        cout << results[i].structure
             << " | " << results[i].order
             << " | Insert: " << results[i].insertionTime << " us"
             << " | Search: " << results[i].searchTime << " us"
             << " | Found: " << results[i].found
             << "\n";
    }

    file.close();

    delete[] sortedRecords;
    delete[] shuffledRecords;

    cout << "\nCSV saved: benchmarks/sorted_shuffled_results.csv\n";

    return 0;
}
