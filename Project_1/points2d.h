// Name: Bryan Comunidad
// Class: CSCI 335
// Proffesor; Prof. Stamos 
// Date: 2/24/2026
// Few comments describing the class Points2D

#ifndef CSCI335_HOMEWORK1_POINTS2D_H_
#define CSCI335_HOMEWORK1_POINTS2D_H_

#include <array>
#include <iostream>
#include <cstddef>
#include <string>
#include <sstream>
// to contain an organize code and prevent name clashes.
namespace teaching_project {

// A class to represent a sequence of 2D points.
// Object allows to work with any type of object (e.g., int, double, etc.).
template<typename Object>
class Points2D {
  public:
    // Default "big five" -- you have to alter them for your assignment.
    // That means that you will remove the "= default" statement.
    //  and you will provide an implementation.

    // Zero-parameter constructor.
    // Set size to 0.
    Points2D() : sequence_(nullptr), size_(0) {}

    // Copy-constructor.
    Points2D(const Points2D &rhs) 
    {
        size_ = rhs.size_;

        if(size_ == 0)
        {
            sequence_ = nullptr;
        } 
        else 
        {
            sequence_ = new std::array<Object, 2>[size_]; // Allocate array of pairs

            for (size_t i = 0; i < size_; ++i) // Copy each point from rhs to this object
            {
                sequence_[i] = rhs.sequence_[i];
            }
        }
    }

    // Copy-assignment. If you have already written
    // the copy-constructor and the move-constructor
    // you can just use:
    //{
    // Points2D copy = rhs;
    // std::swap(*this, copy);
    // return *this;
    // }
    Points2D& operator=(const Points2D &rhs) 
    {
        Points2D copy = rhs; // Calls copy constructor
        std::swap(*this, copy);
        return *this;
    };

    // Move-constructor.
    Points2D(Points2D &&rhs) : sequence_(rhs.sequence_), size_(rhs.size_) // Steal the resources from rhs
    {
        rhs.sequence_ = nullptr;

        rhs.size_ = 0;
    };

    // Move-assignment.
    // Just use std::swap() for all variables.
    Points2D& operator=(Points2D &&rhs) noexcept
    {
        std::swap(sequence_, rhs.sequence_); // Swap the pointers and sizes

        std::swap(size_, rhs.size_); // Swap the sizes

        return *this;
    }

    ~Points2D() 
    {
        delete[] sequence_; // erase old sequence points
    };

    // End of big-five.

    // One parameter constructor.
    Points2D(const std::array<Object, 2>& item) 
    {

        size_ = 1;

        sequence_ = new std::array<Object, 2>[1];

        sequence_[0] = item;

    }

    size_t size() const 
    {
        return size_;
    }

    // @location: an index to a location in the sequence.
    // @returns the point at @location.
    // const version.
    // abort() if out-of-range.
    const std::array<Object, 2>& operator[](size_t location) const 
    {
        if (location >= size_) 
        {
            std::cerr << "Out of range" << std::endl;

            std::abort();
        }

        return sequence_[location];
    }

    //  @c1: A sequence.
    //  @c2: A second sequence.
    //  @return their sum. If the sequences are not of the same size, append the
    //    result with the remaining part of the larger sequence.
    friend Points2D operator+(const Points2D &c1, const Points2D &c2) 
    {
        Points2D result;
        size_t max_size = std::max(c1.size_, c2.size_);
        result.sequence_ = new std::array<Object, 2>[max_size];
        result.size_ = max_size;

        for (size_t i = 0; i < max_size; ++i)  // Loop through each point index up to the maximum size of the two sequences
        {
            std::array<Object, 2> y = {0,0};

            if (i < c1.size_)
            {

                y[0] += c1.sequence_[i][0], y[1] += c1.sequence_[i][1];

            }
            if (i < c2.size_)
            {

                y[0] += c2.sequence_[i][0], y[1] += c2.sequence_[i][1];

            }
            result.sequence_[i] = y;
        }

        return result;
    }

    // Overloading the << operator
    // output the sequence of points
    friend std::ostream &operator<<(std::ostream &out, const Points2D &some_points) 
    {

        if (some_points.size_ == 0)
        {
            out << "()";
            out << '\n';

            return out;
        }
        for (size_t i = 0; i < some_points.size_; ++i) // Loop to print each point in the sequence in the format (x, y)
        {
            out << "(" << some_points.sequence_[i][0] << ", " << some_points.sequence_[i][1] << ")";

            if (i < some_points.size_ - 1) 
            {
                out << " ";
            }
        }

        out << '\n'; //Add newline

        return out;
    }

    // Overloading the >> operator.
    // This operator should read a sequence of points from the input stream.
    friend std::istream &operator>>(std::istream &in, Points2D &some_points) 
    {
        size_t new_size;
        in >> new_size; // Read the size of the sequence

        delete[] some_points.sequence_;
        some_points.size_ = new_size;
        some_points.sequence_ = new std::array<Object, 2>[new_size];

        for (size_t i = 0; i < new_size; i++) 
        {
            in >> some_points.sequence_[i][0] >> some_points.sequence_[i][1]; // Read each point's x and y values
        }

        
        return in;
    }

  private:
    // Sequence of points.
    std::array<Object, 2> *sequence_;
    // Size of sequence.
    size_t size_;
};

}  // namespace teaching_project
#endif // CSCI_335_HOMEWORK1_Points2D_H_
