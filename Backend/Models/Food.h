# include <iostream>
# include <string>
using namespace std;
class Food
{
    //data members 
    private:
    string name;
    double price;
    public:
    // constructor 
    Food()
    {
        name ="unknown"; //set default name
        price =0.0; // default price
    }
    // parameterized constructor 
    Food(string Foodname,double Foodprice)
    {
        name = Foodname;
        price = Foodprice;
    }
    //getter for food name 
    string getname() // getname is basically return foodname
    {
        return name;
    }
    // getter for food price 
    double getprice() // getprice is basically used for return a price 
    {
        return price;
    }
       // Setter to update food name
    void setName(string newName)
    {
        name = newName;
    }

    // Setter to update food price
    void setPrice(double newPrice)
    {
        price = newPrice;
    }

}; // Class ends here

