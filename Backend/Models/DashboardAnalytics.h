#ifndef DASHBOARD_ANALYTICS_H
#define DASHBOARD_ANALYTICS_H
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
// Model class manages dashboard analytics
class DashboardAnalytics
{
private:
    // Count records from a text file
    int countRecords(string fileName)
    {
        ifstream file(fileName);
        // Check whether file exists
        if (!file.is_open())
        {
            return 0;
        }
        int count = 0;
        string line;
        // Count every non-empty record
        while (getline(file, line))
        {
            if (!line.empty())
            {
                count++;
            }
        }
        file.close();
        return count;
    }
public:
    // Constructor
    DashboardAnalytics()
    {
        cout << "Dashboard Analytics Initialized!" << endl;
    }
    // Return total food items
    int getTotalFoods()
    {
        return countRecords("food.txt");
    }

    // Return total orders
    int getTotalOrders()
    {
        return countRecords("orders.txt");
    }

    // Return total riders
    int getTotalRiders()
    {
        return countRecords("riders.txt");
    }
    // Return total delivery zones
    int getTotalZones()
    {
        return countRecords("delivery_zones.txt");
    }

    // Return total promotions
    int getTotalPromotions()
    {
        return countRecords("promotions.txt");
    }
};

#endif
