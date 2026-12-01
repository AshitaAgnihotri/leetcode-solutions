class Cashier {
public:
    
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->nthCustomer = n;
        this->discountPercent = discount;
      
        // Build product ID to price mapping
        for (int i = 0; i < products.size(); ++i) {
            productPriceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        // Increment customer counter and check if current customer gets discount
        customerCount++;
        int currentDiscount = (customerCount % nthCustomer == 0) ? discountPercent : 0;
      
        double totalBill = 0.0;
      
        // Calculate total bill for all products
        for (int i = 0; i < product.size(); ++i) {
            // Calculate cost for current product (price * quantity)
            int productCost = productPriceMap[product[i]] * amount[i];
          
            // Apply discount if applicable and add to total
            totalBill += productCost - (currentDiscount * productCost) / 100.0;
        }
      
        return totalBill;
    }

private:
    int customerCount = 0;                          // Counter for number of customers served
    int nthCustomer;                                // Every nth customer gets discount
    int discountPercent;                            // Discount percentage to apply
    unordered_map<int, int> productPriceMap;        // Map from product ID to price
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */
