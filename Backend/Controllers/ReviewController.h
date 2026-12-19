#ifndef REVIEW_CONTROLLER_H
#define REVIEW_CONTROLLER_H
#include "../Models/ReviewModel.h"
#include "../Views/ReviewView.h"
#include <iostream>
#include <string>
using namespace std;
// Controller connects Review Model and Review View
class ReviewController
{
private:
    // Model manages review data and file operations
    ReviewModel model;
    // View displays review information
    ReviewView view;
public:
    // Display all reviews
    void showAllReviews()
    {
        view.displayHeader();
        view.displayAllReviews(model.getAllReviews());
        view.displayReviewCount(model.getReviewCount());
    }
    // Add a new review
    void addReview(Review review)
    {
        try
        {
            if (model.addReview(review))
            {
                view.displayMessage("Review Added Successfully!");
            }
            else
            {
                view.displayMessage("Review ID Already Exists!");
            }
        }
        catch (exception& e)
        {
            view.displayMessage(e.what());
        }
    }

    // Search review using review ID
    void searchReview(int id)
    {
        Review* review = model.searchReview(id);

        if (review != nullptr)
        {
            view.displayHeader();
            view.displayReview(*review);
        }
        else
        {
            view.displayMessage("Review Not Found!");
        }
    }

    // Update review rating and feedback
    void updateReview(int id, int newRating, string newFeedback)
    {
        try
        {
            if (model.updateReview(id, newRating, newFeedback))
            {
                view.displayMessage("Review Updated Successfully!");
            }
            else
            {
                view.displayMessage("Review Not Found!");
            }
        }
        catch (exception& e)
        {
            view.displayMessage(e.what());
        }
    }

    // Delete review
    void deleteReview(int id)
    {
        if (model.deleteReview(id))
        {
            view.displayMessage("Review Deleted Successfully!");
        }
        else
        {
            view.displayMessage("Review Not Found!");
        }
    }
};

#endif
