#include <iostream>
#include "Models/ReviewModel.h"
using namespace std;
int main()
{
    try
    {
        // Create Review Model object
        ReviewModel model;
        cout << "===== CLOUD BITE REVIEW MODEL TEST =====" << endl;
        // Create a review
        Review review1(
            1101,
            901,
            "Sara Ahmed",
            "Chicken Burger",
            5,
            "Excellent taste and fresh food!"
        );
        // Test Add Review
        if (model.addReview(review1))
            cout << "\nReview Added Successfully!" << endl;
        else
            cout << "\nReview ID Already Exists!" << endl;

        // Display total reviews
        cout << "\nTotal Reviews: "
             << model.getReviewCount() << endl;

        // Test Search Review
        Review* found = model.searchReview(1101);
        if (found != nullptr)
        {
            cout << "\n===== REVIEW FOUND =====" << endl;
            cout << "Review ID: " << found->getReviewID() << endl;
            cout << "Customer ID: " << found->getCustomerID() << endl;
            cout << "Customer: " << found->getCustomerName() << endl;
            cout << "Food: " << found->getFoodName() << endl;
            cout << "Rating: " << found->getRating() << "/5" << endl;
            cout << "Feedback: " << found->getFeedback() << endl;
        }
        // Test Update Review
        if (model.updateReview(
            1101,
            4,
            "Food was delicious but delivery was slightly late."
        ))
        {
            cout << "\nReview Updated Successfully!" << endl;
        }
        // Verify updated review
        found = model.searchReview(1101);

        if (found != nullptr)
        {
            cout << "\n===== UPDATED REVIEW =====" << endl;
            cout << "New Rating: " << found->getRating() << "/5" << endl;
            cout << "New Feedback: " << found->getFeedback() << endl;
        }

        // Test Delete Review
        if (model.deleteReview(1101))
            cout << "\nReview Deleted Successfully!" << endl;

        // Display final count
        cout << "\nFinal Review Count: "
             << model.getReviewCount() << endl;
    }
    catch (exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
