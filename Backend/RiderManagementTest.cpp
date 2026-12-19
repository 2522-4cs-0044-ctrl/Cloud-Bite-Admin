#include <iostream>
#include "Models/RiderModel.h"
#include "Views/RiderView.h"
#include "Controllers/RiderController.h"
using namespace std;
// Main function to test complete Rider MVC
int main()
{
    cout << "===== CLOUD BITE RIDER MVC TEST =====" << endl;
    // Create Rider Model
    RiderModel riderModel;
    // Create Rider View
    RiderView riderView;
    // Create Rider Controller
    RiderController riderController(riderModel, riderView);
    // Start Rider Management System
    riderController.run();
    return 0;
}
