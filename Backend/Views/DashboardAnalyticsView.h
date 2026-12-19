#ifndef DASHBOARD_ANALYTICS_VIEW_H
#define DASHBOARD_ANALYTICS_VIEW_H
#include <iostream>
using namespace std;
// View class displays dashboard analytics
class DashboardAnalyticsView
{
public:
    // Display dashboard heading
    void displayHeader()
    {
        cout << "\n====================================" << endl;
        cout << "       CLOUD BITE ADMIN DASHBOARD" << endl;
        cout << "====================================" << endl;
    }
    // Display all dashboard statistics
    void displayAnalytics(int foods, int orders,
                          int riders, int zones,
                          int promotions)
    {
        cout << "\n========== SYSTEM ANALYTICS ==========" << endl;
        cout << "Total Food Items: " << foods << endl;
        cout << "Total Orders: " << orders << endl;
        cout << "Total Riders: " << riders << endl;
        cout << "Total Delivery Zones: " << zones << endl;
        cout << "Total Promotions: " << promotions << endl;
        cout << "======================================" << endl;
    }
    // Display dashboard footer
    void displayFooter()
    {
        cout << "\nThank you for using Cloud Bite Admin!" << endl;
    }
};

#endif
