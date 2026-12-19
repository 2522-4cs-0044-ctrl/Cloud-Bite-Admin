#include <iostream>
#include "Controllers/ReviewController.h"
using namespace std;
int main()
{
    try
    {
        // Create Review Controller object
        ReviewController controller;
        cout << "===== CLOUD BITE REVIEW MANAGEMENT TEST =====" << endl;
        // Create a review record
        Review review1(
            1102,
            902,
            "Ali Khan",
            "Chicken Biryani",
            5,
            "Amazing taste and excellent quality!"
        );
        // Test Add Review
        cout << "\n===== ADD REVIEW =====" << endl;
        controller.addReview(review1);
        // Test Display All Reviews
        cout << "\n===== DISPLAY ALL REVIEWS =====" << endl;
        controller.showAllReviews();
        // Test Search Review
        cout << "\n===== SEARCH REVIEW =====" << endl;
        controller.searchReview(1102);
        // Test Update Review
        cout << "\n===== UPDATE REVIEW =====" << endl;
        controller.updateReview(
            1102,
            4,
            "Food was tasty and fresh!"
        );
        // Verify Updated Review
        cout << "\n===== UPDATED REVIEW =====" << endl;
        controller.searchReview(1102);
        // Test Delete Review
        cout << "\n===== DELETE REVIEW =====" << endl;
        controller.deleteReview(1102);
        // Display Final Review Records
        cout << "\n===== FINAL REVIEW RECORDS =====" << endl;
        controller.showAllReviews();
    }
    catch (exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }
    return 0;
}
