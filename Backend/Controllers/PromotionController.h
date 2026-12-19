#ifndef PROMOTION_CONTROLLER_H
#define PROMOTION_CONTROLLER_H
#include "../Models/PromotionModel.h"
#include "../Views/PromotionView.h"
using namespace std;
// Controller connects Promotion Model and View
class PromotionController
{
private:
    // Model handles promotion data
    PromotionModel model;
    // View handles display
    PromotionView view;
public:
    // Constructor
    PromotionController()
    {
        cout << "Promotion Controller Initialized!" << endl;
    }

    // Add promotion
    void addPromotion(int id, string code, string type,
                      double value, double minimum, bool active)
    {
        try
        {
            Promotion promotion(id, code, type, value, minimum, active);
            model.addPromotion(promotion);

            view.displaySuccess("Promotion Added!");
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // View all promotions
    void viewPromotions()
    {
        view.displayHeading();
        model.viewPromotions();
    }

    // Update promotion
    void updatePromotion(int id, string code,
                         double value, double minimum)
    {
        try
        {
            model.updatePromotion(id, code, value, minimum);
            view.displaySuccess("Promotion Updated!");
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // Delete promotion
    void deletePromotion(int id)
    {
        try
        {
            model.deletePromotion(id);
            view.displaySuccess("Promotion Deleted!");
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // Search promotion
    void searchPromotion(int id)
    {
        const Promotion* promotion = model.findPromotion(id);

        if (promotion != nullptr)
        {
            view.displayPromotion(*promotion);
        }
        else
        {
            view.displayError("Promotion Not Found!");
        }
    }

    // Activate or deactivate promotion
    void changePromotionStatus(int id, bool active)
    {
        try
        {
            model.changePromotionStatus(id, active);
            view.displaySuccess("Promotion Status Changed!");
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // Apply coupon and display discount
    void applyCoupon(string code, double orderAmount)
    {
        try
        {
            double discount = model.applyCoupon(code, orderAmount);

            view.displayDiscount(orderAmount, discount);
        }
        catch (const exception& error)
        {
            view.displayError(error.what());
        }
    }

    // Display total promotions
    void displayPromotionCount()
    {
        cout << "\nTotal Promotions: "
             << model.getPromotionCount() << endl;
    }
};

#endif
