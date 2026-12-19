#ifndef DASHBOARD_ANALYTICS_CONTROLLER_H
#define DASHBOARD_ANALYTICS_CONTROLLER_H
#include "../Models/DashboardAnalytics.h"
#include "../Views/DashboardAnalyticsView.h"
// Controller connects Model and View
class DashboardAnalyticsController
{
private:
    // Model object
    DashboardAnalytics model;
    // View object
    DashboardAnalyticsView view;
public:
    // Display complete dashboard
    void showDashboard()
    {
        // Display dashboard heading
        view.displayHeader();
        // Get analytics from Model and display through View
        view.displayAnalytics(
            model.getTotalFoods(),
            model.getTotalOrders(),
            model.getTotalRiders(),
            model.getTotalZones(),
            model.getTotalPromotions()
        );
        // Display dashboard footer
        view.displayFooter();
    }
};

#endif
