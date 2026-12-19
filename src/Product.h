#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

class Product {
private:
    string productID;     
    string name;          
    string brand;        
    double price;         
    int    stockQuantity; 
    string expiryDate;    

public:
    Product();                                   
    Product(string id, string name, string brand,
            double price, int stock, string expiryDate);

    string getProductID() const;
    string getName() const;
    string getBrand() const;
    double getPrice() const;
    int    getStockQuantity() const;
    string getExpiryDate() const;

    void setProductID(const string& id);
    void setName(const string& name);
    void setBrand(const string& brand);
    bool setPrice(double price);          
    bool setStockQuantity(int stock);     
    void setExpiryDate(const string& date);

    bool hasStock(int requestedQuantity) const; 
    void display() const;                      

};

#endif
