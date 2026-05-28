#include "Player.hpp"

// Constructor for Player that initializes the name and level, with default values if not provided.
Player::Player(const std::string& name, const size_t& level)
    : name_ { name }
    , level_ { level }

{}

// Define the comparison operators for Player based on their level, which will be used in the heap and sorting operations.
bool Player::operator<(const Player& rhs) const
{
    return level_ < rhs.level_;
}

// Define equality based on player level, which is relevant for the heap and sorting operations.
bool Player::operator==(const Player& rhs) const
{
    return level_ == rhs.level_;
}

// Define the greater-than operator based on player level, which is relevant for the heap and sorting operations.
bool Player::operator>(const Player& rhs) const
{
    return level_ > rhs.level_;
}