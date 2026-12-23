// Prices a European call or put with a binomial tree
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

// Standard normal Cumulative Distribution Function (N(x)): 
// area under the bell curve to the left of x
double N(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0)); 
}

int main() {
    // Read inputs
    bool isCall;
    double start;
    double strike;
    int n;
    double sigma;
    double T;
    double r;
    double p;
    

    std::cout << "1 for call or 0 for put?" << std::endl;
    std::cin >> isCall;
    std::cout << "start\n" "strike\n" "n\n" "sigma\n" "T\n" "r\n";
    std::cin >> start >> strike >> n >> sigma >> T >> r;

    // Calculate u and d based on volatility and time
    double u = std::exp(sigma * std::sqrt(T / n));
    double d = 1.0 / u;

    double growth = std::exp(r * T / n);

    // Risk-neutral probability of an up move, need d < 1+r < u
    p = (growth - d)/(u - d);
    if(p < 0 || p > 1) {
        std::cout << "error - p invalid";
        return 1;
    }
    std::vector<double> v(n+1);
    double payoff;

    // Option payoff at each final stock price (k = number of up moves)
    for(int k = 0; k <= n; k++) {
        double final_price = start * std::pow(u, k) * std::pow(d, n - k);
        if (isCall) {
            payoff = std::max(final_price - strike, 0.0);
        } else {
            payoff = std::max(strike - final_price, 0.0);
        }
        v[k] = payoff;
    }
    
    //Step back to today: weighted average, discounted by one step
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n - i; j++) {
            v[j] = (p * v[j + 1] + (1 - p) * v[j]) / growth;
        }
    }

    //Option price today
    std::cout << "Binomial tree price: " << v[0] << std::endl;

    // Black-Scholes price, to check the tree
    double d1 = std::log(start / strike) + ((r + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
    double d2 = d1 - sigma * std::sqrt(T);
    if(isCall) {
        double bs_call = start * N(d1) - strike * std::exp(-r * T) * N(d2);
        std::cout << "Black-Scholes call price: " << bs_call << std::endl;
    } else {
        double bs_put = strike * std::exp(-r * T) * N(-d2) - start * N(-d1);
        std::cout << "Black-Scholes put price: " << bs_put << std::endl;
    }

    return 0;
}