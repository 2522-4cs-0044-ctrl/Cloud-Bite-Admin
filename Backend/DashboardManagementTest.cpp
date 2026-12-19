#include <iostream>
#include "Controllers/DashboardAnalyticsController.h"
using namespace std;
int main()
{
    cout << "\n===== CLOUD BITE DASHBOARD MANAGEMENT =====" << endl;
    // Create Dashboard Controller object
    DashboardAnalyticsController controller;
    // Display dashboard using MVC architecture
    controller.showDashboard();
    return 0;
}
