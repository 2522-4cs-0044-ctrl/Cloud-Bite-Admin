#include <iostream>
#include "Models/Admin.h"
using namespace std;
// Main function to test access specifiers
int main()
{
    cout << "===== CLOUD BITE ACCESS SPECIFIER TEST =====" << endl;
    // Create Admin object
    Admin admin1("Mahkan", "admin1@cloudbite.com");
    // Public function can be accessed outside the class
    admin1.displayRole();
    // Public static function can also be accessed
    cout << "\nTotal Admins: " << Admin::getAdminCount() << endl;
    // Private and protected members cannot be accessed directly
    // admin1.adminCount; // Error: private member
    // admin1.name;       // Error: protected member
    // admin1.email;      // Error: protected member

    return 0;
}
