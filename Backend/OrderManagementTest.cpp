#include <iostream>
#include "Controllers/OrderController.h"
#include "Views/OrderView.h"
using namespace std;
// Main function for Order Management System
int main()
{
    // Create Model object
    OrderModel orderModel;
    // Create View object
    OrderView orderView;
    // Connect Controller with Model
    OrderController orderController(orderModel);
    int choice;
    // Display welcome message
    cout << "===== CLOUD BITE ORDER MANAGEMENT SYSTEM =====" << endl;
    // Repeat menu until Admin exits
    do
    {
        // Display menu
        orderView.displayMenu();
        // Get Admin choice
        cin >> choice;
        // Perform action according to choice
        switch (choice)
        {
            case 1:
            {
                // Variables for new order information
                int id, quantity;
                double amount;
                string customer, food, status;

                // Get order information from View
                orderView.getOrderInput(
                    id, customer, food, quantity, amount, status
                );

                // Send order information to Controller
                orderController.addOrder(
                    id, customer, food, quantity, amount, status
                );

                break;
            }

            case 2:
            {
                // Display all orders
                orderController.viewOrders();

                break;
            }

            case 3:
            {
                // Get order ID from View
                int id = orderView.getOrderId();

                // Get new status from View
                string status = orderView.getNewStatus();

                // Update order through Controller
                orderController.updateOrderStatus(id, status);

                break;
            }

            case 4:
            {
                // Display total number of orders
                cout << "\nTotal Orders: "
                     << orderController.getOrderCount() << endl;

                break;
            }

            case 5:
            {
                // Exit the system
                orderView.displayMessage(
                    "Thank you for using Cloud Bite!"
                );

                break;
            }

            default:
            {
                // Handle invalid menu choice
                orderView.displayMessage(
                    "Invalid choice! Please try again."
                );
            }
        }

    } while (choice != 5);

    return 0;
}
