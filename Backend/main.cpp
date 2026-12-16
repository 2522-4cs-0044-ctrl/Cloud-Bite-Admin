# include <iostream>
# include "Models/Food.h"
using namespace std;
int main()
{
    // creating an object using default constructor 
    Food food1; // call a default constructor
    // creating an object using parameterized constructor 
    Food food2("chicken biryani",450);
    // dislaying food details 
    cout << "Food 1:"<<food1.getname()<<endl;
    cout << "price:"<<food1.getprice()<<endl;
    cout <<"\nFood 2:"<<food2.getname()<<endl;
    cout << "price:"<<food2.getprice()<<endl;
    return 0;
}