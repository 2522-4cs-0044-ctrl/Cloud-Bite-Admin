#include <iostream>
#include "Models/DashboardAnalytics.h"
using namespace std;
int main()
{
    // Create Dashboard Analytics object
    DashboardAnalytics dashboard;
    // Display dashboard information
    cout << "\n===== CLOUD BITE DASHBOARD TEST =====" << endl;
    cout << "Total Food Items: " << dashboard.getTotalFoods() << endl;
    cout << "Total Orders: " << dashboard.getTotalOrders() << endl;
    cout << "Total Riders: " << dashboard.getTotalRiders() << endl;
    cout << "Total Delivery Zones: " << dashboard.getTotalZones() << endl;
    cout << "Total Promotions: " << dashboard.getTotalPromotions() << endl;
    return 0;
}
