#ifndef REVIEW_H
#define REVIEW_H
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// Review Model class
class Review
{
private:
    // Private data members (Data Hiding)
    int reviewID;
    int customerID;
    string customerName;
    string foodName;
    int rating;
    string feedback;
public:
    // Default constructor
    Review()
    {
        reviewID = 0;
        customerID = 0;
        customerName = "";
        foodName = "";
        rating = 0;
        feedback = "";
    }
    // Parameterized constructor
    Review(int rID, int cID, string name,
           string food, int rate, string comment)
    {
        setReviewID(rID);
        setCustomerID(cID);
        setCustomerName(name);
        setFoodName(food);
        setRating(rate);
        setFeedback(comment);
    }
    // Set review ID
    void setReviewID(int id)
    {
        if (id <= 0)
            throw invalid_argument("Review ID must be positive!");

        reviewID = id;
    }
    // Set customer ID
    void setCustomerID(int id)
    {
        if (id <= 0)
            throw invalid_argument("Customer ID must be positive!");

        customerID = id;
    }
    // Set customer name
    void setCustomerName(string name)
    {
        if (name.empty())
            throw invalid_argument("Customer name cannot be empty!");

        customerName = name;
    }

    // Set food name
    void setFoodName(string food)
    {
        if (food.empty())
            throw invalid_argument("Food name cannot be empty!");

        foodName = food;
    }

    // Set rating (1 to 5 stars)
    void setRating(int rate)
    {
        if (rate < 1 || rate > 5)
            throw invalid_argument("Rating must be between 1 and 5!");

        rating = rate;
    }

    // Set customer feedback
    void setFeedback(string comment)
    {
        if (comment.empty())
            throw invalid_argument("Feedback cannot be empty!");

        feedback = comment;
    }

    // Get review ID
    int getReviewID()
    {
        return reviewID;
    }

    // Get customer ID
    int getCustomerID()
    {
        return customerID;
    }

    // Get customer name
    string getCustomerName()
    {
        return customerName;
    }

    // Get food name
    string getFoodName()
    {
        return foodName;
    }

    // Get rating
    int getRating()
    {
        return rating;
    }

    // Get feedback
    string getFeedback()
    {
        return feedback;
    }
};

#endif
