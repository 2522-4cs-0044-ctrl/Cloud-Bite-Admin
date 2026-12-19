#ifndef REVIEW_MODEL_H
#define REVIEW_MODEL_H
#include "Review.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;
// Model class manages review records
class ReviewModel
{
private:
    // STL vector stores review objects
    vector<Review> reviews;
    // Save all reviews into file
    void saveToFile()
    {
        ofstream file("reviews.txt");
        if (!file.is_open())
            throw runtime_error("Unable to open reviews file!");
        // Write review records
        for (int i = 0; i < reviews.size(); i++)
        {
            file << reviews[i].getReviewID() << "|"
                 << reviews[i].getCustomerID() << "|"
                 << reviews[i].getCustomerName() << "|"
                 << reviews[i].getFoodName() << "|"
                 << reviews[i].getRating() << "|"
                 << reviews[i].getFeedback() << endl;
        }
        file.close();
    }
    // Load reviews from file
    void loadFromFile()
    {
        ifstream file("reviews.txt");
        // Start with empty records if file does not exist
        if (!file.is_open())
            return;
        string line;
        while (getline(file, line))
        {
            stringstream ss(line);
            string id, customerID, name;
            string food, rating, feedback;
            getline(ss, id, '|');
            getline(ss, customerID, '|');
            getline(ss, name, '|');
            getline(ss, food, '|');
            getline(ss, rating, '|');
            getline(ss, feedback);
            try
            {
                // Check required fields
                if (!id.empty() && !customerID.empty() &&
                    !name.empty() && !food.empty() &&
                    !rating.empty() && !feedback.empty())
                {
                    Review review(
                        stoi(id),
                        stoi(customerID),
                        name,
                        food,
                        stoi(rating),
                        feedback
                    );

                    reviews.push_back(review);
                }
            }
            catch (...)
            {
                cout << "Invalid review record skipped!" << endl;
            }
        }

        file.close();
    }

public:

    // Constructor loads saved reviews
    ReviewModel()
    {
        loadFromFile();
    }

    // Add a new review
    bool addReview(Review review)
    {
        // Check duplicate review ID
        for (int i = 0; i < reviews.size(); i++)
        {
            if (reviews[i].getReviewID() ==
                review.getReviewID())
            {
                return false;
            }
        }

        reviews.push_back(review);
        saveToFile();

        return true;
    }

    // Return all reviews
    vector<Review> getAllReviews()
    {
        return reviews;
    }

    // Search review by ID
    Review* searchReview(int id)
    {
        for (int i = 0; i < reviews.size(); i++)
        {
            if (reviews[i].getReviewID() == id)
            {
                return &reviews[i];
            }
        }

        return nullptr;
    }

    // Update review rating and feedback
    bool updateReview(int id, int newRating, string newFeedback)
    {
        for (int i = 0; i < reviews.size(); i++)
        {
            if (reviews[i].getReviewID() == id)
            {
                // Validate new review details
                reviews[i].setRating(newRating);
                reviews[i].setFeedback(newFeedback);

                saveToFile();

                return true;
            }
        }

        return false;
    }

    // Delete review
    bool deleteReview(int id)
    {
        for (int i = 0; i < reviews.size(); i++)
        {
            if (reviews[i].getReviewID() == id)
            {
                reviews.erase(reviews.begin() + i);
                saveToFile();

                return true;
            }
        }

        return false;
    }

    // Return total review count
    int getReviewCount()
    {
        return reviews.size();
    }
};

#endif
