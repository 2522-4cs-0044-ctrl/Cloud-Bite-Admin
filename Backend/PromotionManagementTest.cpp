#include <iostream>
#include "Controllers/PromotionController.h"
using namespace std;
int main()
{
    // Create Promotion Controller object
    PromotionController controller;
    cout << "\n===== CLOUD BITE PROMOTION MVC TEST =====" << endl;
    // Add promotions
    cout << "\n===== ADD PROMOTIONS =====" << endl;
    controller.addPromotion(801, "MEAL20", "Percentage", 20, 500, true);
    controller.addPromotion(802, "FLAT150", "Fixed", 150, 300, true);
    controller.addPromotion(803, "NEWUSER30", "Percentage", 30, 200, false);
    // View all promotions
    cout << "\n===== VIEW PROMOTIONS =====" << endl;
    controller.viewPromotions();
    // Search promotion
    cout << "\n===== SEARCH PROMOTION =====" << endl;
    controller.searchPromotion(801);
    // Apply coupon
    cout << "\n===== APPLY COUPON =====" << endl;
    controller.applyCoupon("MEAL20", 1000);
    // Update promotion
    cout << "\n===== UPDATE PROMOTION =====" << endl;
    controller.updatePromotion(801, "MEAL25", 25, 500);
    // Activate promotion
    cout << "\n===== ACTIVATE PROMOTION =====" << endl;
    controller.changePromotionStatus(803, true);
    // Display total promotions
    controller.displayPromotionCount();
    // Delete promotion
    cout << "\n===== DELETE PROMOTION =====" << endl;
    controller.deletePromotion(802);
    // View final promotions
    cout << "\n===== FINAL PROMOTIONS =====" << endl;
    controller.viewPromotions();
    // Test invalid coupon
    cout << "\n===== INVALID COUPON TEST =====" << endl;
    controller.applyCoupon("INVALID", 1000);
    cout << "\n===== PROMOTION MVC TEST COMPLETED =====" << endl;
    return 0;
}
