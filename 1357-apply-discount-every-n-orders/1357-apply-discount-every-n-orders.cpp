class Cashier {
public:
    int n, discount, cnt = 0; // n-th customer, discount %, aur ab tak aaye customers ka count
    int price[201];           // product ID (1 se 200) -> price ka O(1) lookup array

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;

        // har product ID ka price array mein store kar lo
        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;

        // sabhi items ka subtotal calculate karo (price * quantity)
        for (int i = 0; i < product.size(); i++) {
            bill += price[product[i]] * amount[i];
        }

        cnt++; // naya customer aaya, count badhao

        // har n-th customer par discount apply karo
        if (cnt % n == 0) {
            bill *= (100 - discount) / 100.0; // 100.0 float division ke liye
        }

        return bill;
    }
};