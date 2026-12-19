#ifndef PROMOTION_MODEL_H
#define PROMOTION_MODEL_H
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include "Promotion.h"
using namespace std;
// Model class manages promotion records and file handling
class PromotionModel
{
private:
    // STL vector stores all promotions
    vector<Promotion> promotions;
    // File used to save promotion records
    string fileName = "promotions.txt";
    // Save all promotions into file
    void saveToFile()
    {
        ofstream file(fileName);

        if (!file.is_open())
            throw runtime_error("Unable to open promotions file!");

        for (const Promotion& promotion : promotions)
        {
            file << promotion.getPromotionId() << "|"
                 << promotion.getCouponCode() << "|"
                 << promotion.getDiscountType() << "|"
                 << promotion.getDiscountValue() << "|"
                 << promotion.getMinimumOrder() << "|"
                 << promotion.getIsActive() << endl;
        }

        file.close();
    }

    // Load saved promotions from file
    void loadFromFile()
    {
        ifstream file(fileName);

        if (!file.is_open())
            return;

        string line;

        while (getline(file, line))
        {
            try
            {
                stringstream ss(line);

                string idText, code, type;
                string valueText, minimumText, activeText;

                getline(ss, idText, '|');
                getline(ss, code, '|');
                getline(ss, type, '|');
                getline(ss, valueText, '|');
                getline(ss, minimumText, '|');
                getline(ss, activeText, '|');

                int id = stoi(idText);
                double value = stod(valueText);
                double minimum = stod(minimumText);
                bool active = (activeText == "1");

                // Prevent duplicate promotion IDs
                bool duplicate = false;

                for (const Promotion& existing : promotions)
                {
                    if (existing.getPromotionId() == id)
                    {
                        duplicate = true;
                        break;
                    }
                }

                // Add valid and unique records
                if (!duplicate)
                {
                    promotions.emplace_back(
                        id, code, type, value, minimum, active
                    );
                }
            }
            catch (const exception&)
            {
                // Skip invalid records
            }
        }

        file.close();
    }

public:

    // Constructor loads saved promotions
    PromotionModel()
    {
        loadFromFile();
        cout << "Promotion Model Initialized!" << endl;
    }

    // Add a new promotion
    void addPromotion(const Promotion& promotion)
    {
        for (const Promotion& existing : promotions)
        {
            if (existing.getPromotionId() == promotion.getPromotionId())
                throw runtime_error("Promotion ID already exists!");

            if (existing.getCouponCode() == promotion.getCouponCode())
                throw runtime_error("Coupon code already exists!");
        }

        promotions.push_back(promotion);
        saveToFile();

        cout << "Promotion added successfully!" << endl;
    }

    // Display all promotions
    void viewPromotions() const
    {
        cout << "\n===== ALL PROMOTIONS =====" << endl;

        if (promotions.empty())
        {
            cout << "No promotions available!" << endl;
            return;
        }

        for (const Promotion& promotion : promotions)
        {
            promotion.displayPromotion();
        }
    }

    // Update a promotion
    void updatePromotion(int id, string code,
                         double value, double minimum)
    {
        for (Promotion& promotion : promotions)
        {
            if (promotion.getPromotionId() == id)
            {
                promotion.setCouponCode(code);
                promotion.setDiscountValue(value);
                promotion.setMinimumOrder(minimum);

                saveToFile();

                cout << "Promotion updated successfully!" << endl;
                return;
            }
        }

        throw runtime_error("Promotion not found!");
    }

    // Delete a promotion
    void deletePromotion(int id)
    {
        for (auto it = promotions.begin(); it != promotions.end(); ++it)
        {
            if (it->getPromotionId() == id)
            {
                promotions.erase(it);
                saveToFile();

                cout << "Promotion deleted successfully!" << endl;
                return;
            }
        }

        throw runtime_error("Promotion not found!");
    }

    // Search promotion using ID
    const Promotion* findPromotion(int id) const
    {
        for (const Promotion& promotion : promotions)
        {
            if (promotion.getPromotionId() == id)
                return &promotion;
        }

        return nullptr;
    }

    // Activate or deactivate a promotion
    void changePromotionStatus(int id, bool active)
    {
        for (Promotion& promotion : promotions)
        {
            if (promotion.getPromotionId() == id)
            {
                promotion.setActive(active);
                saveToFile();

                cout << "Promotion status updated!" << endl;
                return;
            }
        }

        throw runtime_error("Promotion not found!");
    }

    // Validate coupon and calculate discount
    double applyCoupon(string code, double orderAmount) const
    {
        for (const Promotion& promotion : promotions)
        {
            if (promotion.getCouponCode() == code)
            {
                return promotion.calculateDiscount(orderAmount);
            }
        }

        throw runtime_error("Invalid coupon code!");
    }

    // Return total promotions
    int getPromotionCount() const
    {
        return static_cast<int>(promotions.size());
    }
};

#endif
