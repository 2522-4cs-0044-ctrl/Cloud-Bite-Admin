#ifndef REVIEW_VIEW_H
#define REVIEW_VIEW_H
#include <iostream>
#include <string>
#include <vector>
#include "../Models/Review.h"
using namespace std;
// View class displays review information
class ReviewView
{
public:
    // Display review management heading
    void displayHeader()
    {
        cout << "\n====================================" << endl;
        cout << "       CLOUD BITE REVIEW MANAGEMENT" << endl;
        cout << "====================================" << endl;
    }
    // Display one review
    void displayReview(Review review)
    {
        cout << "\nReview ID: " << review.getReviewID() << endl;
        cout << "Customer ID: " << review.getCustomerID() << endl;
        cout << "Customer Name: " << review.getCustomerName() << endl;
        cout << "Food Name: " << review.getFoodName() << endl;
        cout << "Rating: " << review.getRating() << "/5 Stars" << endl;
        cout << "Feedback: " << review.getFeedback() << endl;
        cout << "------------------------------------" << endl;
    }
    // Display all reviews
    void displayAllReviews(vector<Review> reviews)
    {
        cout << "\n========== ALL REVIEWS ==========" << endl;
        if (reviews.empty())
        {
            cout << "No reviews found!" << endl;
            return;
        }

        for (int i = 0; i < reviews.size(); i++)
        {
            displayReview(reviews[i]);
        }
    }
    // Display total review count
    void displayReviewCount(int count)
    {
        cout << "\nTotal Reviews: " << count << endl;
    }
    // Display operation message
    void displayMessage(string message)
    {
        cout << "\n" << message << endl;
    }
};

#endif
