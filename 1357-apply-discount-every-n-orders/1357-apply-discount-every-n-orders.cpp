class Cashier {
private:
    int discountInterval;
    int discountPercent;
    int customerCount;
    unordered_map<int, int> productPrice;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        discountInterval = n;
        discountPercent = discount;
        customerCount = 0;

        for (int index = 0; index < products.size(); index++) {
            productPrice[products[index]] = prices[index];
        }
    }

    double getBill(const vector<int>& product, const vector<int>& amount) {
        customerCount++;

        long long subtotal = 0;
        for (int index = 0; index < product.size(); index++) {
            subtotal += 1LL * amount[index] * productPrice[product[index]];
        }

        if (customerCount % discountInterval == 0) {
            return subtotal * (100.0 - discountPercent) / 100.0;
        }

        return static_cast<double>(subtotal);
    }
};