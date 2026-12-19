#include <iostream>
#include "Models/PromotionModel.h"
using namespace std;
int main()
{
    try
    {
        // Create Promotion Model object
        PromotionModel promotionModel;
        cout << "===== CLOUD BITE PROMOTION TEST =====" << endl;
        // Add promotions
        cout << "\n===== ADDING PROMOTIONS =====" << endl;
        promotionModel.addPromotion(
            Promotion(701, "CLOUD20", "Percentage", 20, 500, true)
        );
        promotionModel.addPromotion(
            Promotion(702, "SAVE100", "Fixed", 100, 300, true)
        );
        promotionModel.addPromotion(
            Promotion(703, "WELCOME50", "Percentage", 50, 200, false)
        );
        // Display all promotions
        cout << "\n===== VIEW ALL PROMOTIONS =====" << endl;
        promotionModel.viewPromotions();
        // Search promotion
        cout << "\n===== SEARCH PROMOTION =====" << endl;
        const Promotion* foundPromotion =
            promotionModel.findPromotion(701);
        if (foundPromotion != nullptr)
        {
            foundPromotion->displayPromotion();
        }
        else
        {
            cout << "Promotion not found!" << endl;
        }
        // Calculate percentage discount
        cout << "\n===== APPLY CLOUD20 COUPON =====" << endl;

        double discount =
            promotionModel.applyCoupon("CLOUD20", 1000);
        cout << "Order Amount: PKR 1000" << endl;
        cout << "Discount: PKR " << discount << endl;
        cout << "Final Amount: PKR " << 1000 - discount << endl;
        // Calculate fixed discount
        cout << "\n===== APPLY SAVE100 COUPON =====" << endl;
        double fixedDiscount =
            promotionModel.applyCoupon("SAVE100", 800);
        cout << "Discount: PKR " << fixedDiscount << endl;
        cout << "Final Amount: PKR "
             << 800 - fixedDiscount << endl;
        // Update promotion
        cout << "\n===== UPDATE PROMOTION =====" << endl;
        promotionModel.updatePromotion(
            701, "CLOUD25", 25, 500
        );
        // Activate inactive promotion
        cout << "\n===== ACTIVATE PROMOTION =====" << endl;
        promotionModel.changePromotionStatus(703, true);
        // Display total promotions
        cout << "\nTotal Promotions: "<< promotionModel.getPromotionCount() << endl;
        // Display updated promotions
        promotionModel.viewPromotions();
        // Delete promotion
        cout << "\n===== DELETE PROMOTION =====" << endl;
        promotionModel.deletePromotion(702);
        // Display final promotions
        promotionModel.viewPromotions();
        // Test invalid coupon
        cout << "\n===== INVALID COUPON TEST =====" << endl;
        try
        {
            promotionModel.applyCoupon("WRONGCODE", 1000);
        }
        catch (const exception& error)
        {
            cout << "Error: " << error.what() << endl;
        }

        cout << "\n===== PROMOTION TEST COMPLETED =====" << endl;
    }
    catch (const exception& error)
    {
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
