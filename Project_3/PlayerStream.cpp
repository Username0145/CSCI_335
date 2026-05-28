#include "PlayerStream.hpp"

// Constructor for VectorPlayerStream that initializes the stream with a vector of Player objects and sets the initial position to 0.
VectorPlayerStream::VectorPlayerStream(const std::vector<Player>& players)
    : players_ (players), position_(0)

{
}

// Retrieves the next Player in the stream, throwing an exception if there are no more players remaining.
Player VectorPlayerStream::nextPlayer() {

    // Check if the current position is beyond the end of the players vector, 
    // and if so, throw a runtime error indicating that there are no more players to fetch.
    if (position_ >= players_.size())
    {

        throw std::runtime_error("No more players remaining in stream.");

    }

    Player next = players_[position_];

    position_++;

    return next;
}

// Returns the number of players remaining in the stream by calculating the 
// difference between the total number of players and the current position.
size_t VectorPlayerStream::remaining() const 
{

    return players_.size() - position_;
    
}