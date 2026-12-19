#include <iostream>
#include "Models/Admin.h"
using namespace std;
// Main function to test Admin destructor
int main()
{
    cout << "===== CLOUD BITE DESTRUCTOR TEST =====" << endl;
    // Create a separate scope
    {
        // Create first Admin object
        Admin admin1("Mahkan", "admin1@cloudbite.com");
        // Create second Admin object
        Admin admin2("Muqaddas");
        // Display total Admin count
        cout << "\nTotal Admins: " << Admin::getAdminCount() << endl;
    } // Objects are destroyed automatically here
    // Display count after destruction
    cout << "\nTotal Admins After Destruction: "<< Admin::getAdminCount() << endl;
    return 0;
}
