#include "Leaderboard.hpp"
#include <algorithm>    // for reverse, pop_heap, and make_heap
#include <chrono>

/**
 * @brief Constructor for RankingResult with top players, cutoffs, and elapsed time.
 *
 * @param top Vector of top-ranked Player objects, in sorted order.
 * @param cutoffs Map of player count thresholds to minimum level cutoffs.
 *   NOTE: This is only ever non-empty for Online::rankIncoming().
 *         This parameter & the corresponding member should be empty
 *         for all Offline algorithms.
 * @param elapsed Time taken to calculate the ranking, in seconds.
 */

 // initializes the member variables of the RankingResult class with the provided parameters.
RankingResult::RankingResult(const std::vector<Player>& top, const std::unordered_map<size_t, size_t>& cutoffs, double elapsed)
    : top_ { top }
    , cutoffs_ { cutoffs }
    , elapsed_ { elapsed }
{
}

// Offline ranking algorithm that uses a heap to find the top K players.
RankingResult Offline::heapRank(std::vector<Player>& players) {
    
    size_t k = players.size() / 10;

    auto start = std::chrono::high_resolution_clock::now();

    // Define a comparator for the min-heap based on player levels
    auto check = [](const Player& a, const Player& b) 
    {

        return a.level_ < b.level_;

    };

    std::make_heap(players.begin(), players.end(), check);

    // Extract the top K players from the heap
    for (size_t i = 0; i < k; i++) 
    {

        std::pop_heap(players.begin(), players.end() - i, check);

    }

    //std::reverse(players.end() - k, players.end());

    auto end = std::chrono::high_resolution_clock::now();

    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();

    std::vector<Player> top(players.end() - k, players.end());

    return RankingResult(top, {}, elapsed);
}

// Helper function for quickSelect to partition the vector around a pivot.
size_t Offline::partition(std::vector<Player>& players, size_t left, size_t right)
{
    Player pivot = players[right];
    size_t i = left;    // small element 

    // iterate through the vector and move elements smaller than the pivot to the left
    for(size_t f = left; f < right; f++) 
    {
        
        // if current element is smaller than or equal to the pivot, 
        // swap it with the element at index i and increment i
        if (players[f].level_ <= pivot.level_) 
        {

            std::swap(players[i], players[f]);
            i++;

        }
    }

    //final swap 
    std::swap(players[i], players[right]);
    return i;
}

// Helper function for quickSelect to recursively find the k-th largest element in the vector.
void Offline::quickSelect(std::vector<Player>& players, size_t left, size_t right, size_t k) 
{
    if (left >= right) //base case
    {

        return;

    }

    // Use partition function to get pivot's last position
    size_t pIndex = Offline::partition(players, left, right);

    // top k elements are already on  the right side
    if (pIndex == k)
    {

        return;

    }

    // pivot is in left, k is in right
    else if (pIndex > k)
    {

        quickSelect(players, left, pIndex - 1, k);

    }

    // pivot is in right, k is in left
    else 
    {
        quickSelect(players, pIndex + 1, right, k);
    }

}

// Helper function for quickSelect to sort the top K elements in ascending order.
void Offline::quickSort(std::vector<Player>& players, size_t left, size_t right) {
    if (left >= right) //base case
    {

        return;

    }
    
    size_t Index = Offline::partition(players, left, right);

    // recursively sort elements before and after partition
    if (Index > 0) 
    {

        // sort left side of pivot
        Offline::quickSort(players, left, Index - 1);

    }

    // sort right side of pivot
    Offline::quickSort(players, Index + 1, right);
    
}


// Online ranking algorithm that maintains a min-heap of the top K players seen so far.
RankingResult Offline::quickSelectRank(std::vector<Player>& players) 
{
    size_t k = players.size() / 10; // calculate the number of top players to select (10% of total players)

    auto start = std::chrono::high_resolution_clock::now();

    // Use quickSelect to partition the vector such that the top K players are in the last K positions
    if (k > 0) 
    {
        Offline::quickSelect(players, 0, players.size() -1, players.size() - k);
    Offline::quickSort(players, players.size() - k, players.size() - 1);
    }

    auto end = std::chrono::high_resolution_clock::now();

    double elapsed = std::chrono::duration<double, std::milli>(end - start).count();

    std::vector<Player> top(players.end() - k, players.end());

    return RankingResult(top, {}, elapsed);

}

// Helper function to replace the minimum element in the min-heap 
// with a new player and maintain the heap property.
void Online::replaceMin(PlayerIt first, PlayerIt last, Player& target) 
{
    *first = target;    // replace the root with target

    size_t size = last - first;
    size_t i = 0;

    // maintain the min-heap property by percolating the new root down the heap
    while (true) 
    {
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;
        size_t curr = i;

        // if left leave exists and is small
        if (left < size && (*(first + left)).level_ < (*(first + curr)).level_)
        {

            curr = left;

        }

        // if right leave exists and is smaller than current, update current
        if (right < size && (*(first + right)).level_ < (*(first + curr)).level_) 
        {

            curr = right;

        }
    
        // if leave is smaller than current, swap and move down
        if (curr != i) 
        {

            std::swap(*(first + i), *(first + curr));
            i = curr;

        }

        else 
        {

            break;

        }
    }
}

// Online ranking algorithm that maintains a min-heap of the top K players seen so far.
RankingResult Online::rankIncoming(PlayerStream& stream, const size_t& reporting_interval)
{
    // Define a comparator for the min-heap based on player levels
    auto compare = [](const Player& a, const Player& b)
    {

        return a.level_ > b.level_;

    };

    std::vector<Player> heap;
    std::unordered_map<size_t, size_t> cutoffs;
    size_t count = 0;
    double elapsed = 0;
    
    auto start_total = std::chrono::high_resolution_clock::now();

    // Fill the heap with the first K players from the stream
    while (heap.size() < reporting_interval && stream.remaining() > 0)
    {
        heap.push_back(stream.nextPlayer());
        count++;
    }

    // If there are no players in the stream, return an empty result with elapsed time
    if (heap.empty())
    {
        auto end_total = std::chrono::high_resolution_clock::now();
        elapsed += std::chrono::duration<double, std::milli>(end_total - start_total).count();
        return RankingResult({}, {}, elapsed);
    }

    std::make_heap(heap.begin(), heap.end(), compare);

    
    cutoffs[count] = heap.front().level_;

    
    // Process the remaining players in the stream, maintaining the top K players in the heap
    while (stream.remaining() > 0)
    {
        Player p = stream.nextPlayer();
        count++;

        auto start = std::chrono::high_resolution_clock::now();

        // If the new player has a higher level than the minimum in the heap, 
        // replace the minimum and maintain the heap property
        if (p.level_ > heap.front().level_)
        {
            Online::replaceMin(heap.begin(), heap.end(), p);
        }

        // Record the cutoff level at the specified reporting intervals
        if (count % reporting_interval == 0)
        {
            cutoffs[count] = heap.front().level_;
        }

        auto end = std::chrono::high_resolution_clock::now();
        elapsed += std::chrono::duration<double, std::milli>(end - start).count();
    }

    
    cutoffs[count] = heap.front().level_;

    // Sort the final heap of top K players in ascending order by level before returning the result
    std::sort(heap.begin(), heap.end(),
              [](const Player& a, const Player& b)
              {
                  return a.level_ < b.level_;
              });

    auto end_total = std::chrono::high_resolution_clock::now();
    elapsed += std::chrono::duration<double, std::milli>(end_total - start_total).count();

    return RankingResult(heap, cutoffs, elapsed);

}
