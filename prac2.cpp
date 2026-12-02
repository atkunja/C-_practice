#include <iostream>
#include <string>
using namespace std;
#include <vector>
#include <cmath>


class Stock {
private:
    string symbol;
    vector<double> prices;

public:
    Stock(string s) {
        symbol = s;
    };

    double getAverageReturn() {
        vector<double> returns = getDailyReturns();
        if (returns.empty()) {
            return 0;
        }
        double sum = 0;
        for(double i: returns) {
            sum += i;
        }
        double average = (sum /returns.size());
        return average;
    }

    double getVariance() {
        vector<double> returns = getDailyReturns();
        if (returns.empty()) {
            return 0;
        }


        double average = getAverageReturn();
        double sum_of_squared_differences = 0;

        for(int i = 0; i < returns.size(); i++) {
            double subtracted_difference = (returns[i] - average);
            sum_of_squared_differences += subtracted_difference * subtracted_difference;
        }
        double variance = sum_of_squared_differences / returns.size();
        return variance;
    } 

    double getVolatility() {
        double volatility = sqrt(getVariance());
        return volatility;
    }

    double getAnnualizedVolatility() {
        double volatility_annual = getVolatility() * sqrt(252);
        return volatility_annual;
    }



    vector<double> getDailyReturns() {
        vector<double> returns;
        for(int i = 1; i < prices.size(); i++) {
            double percentage = (((prices[i] - prices[i-1]) / prices[i-1]) * 100);
            returns.push_back(percentage);
        }
        return returns;
    }

    void addPrice(double price) {
        prices.push_back(price);
    };

    double getTotalReturn() {
        if (prices.size() < 2 || prices.front() == 0) { 
            return 0;
        };
        double pReturn = ((prices.back() - prices.front()) / prices.front()) * 100 ;
        
        return pReturn;
    };

    double getSharpeRatio() {
        double volatility = getVolatility();
        if (volatility == 0) {
            return 0;
        }
        double average = getAverageReturn();
        double sharpe_Ratio = ((average / volatility) * sqrt(252));
        return sharpe_Ratio;

    }
    double getMaxDrawdown() {
        if(prices.empty()) {
            return 0;
        }
        double peak = prices[0];
        double maxDrawdown = 0;
        double current_drawdown;
        for (int i = 0; i < prices.size(); i++) {
            if (prices[i] > peak) {
                peak = prices[i];
            }
            current_drawdown = (((peak - prices[i]) / peak) * 100);
            if (current_drawdown > maxDrawdown) {
                maxDrawdown = current_drawdown;
            }
        }
        return maxDrawdown;
    }
    double getCovariance(Stock& other) {
        vector<double> returns1 = getDailyReturns();
        vector<double> returns2 = other.getDailyReturns();

        if (returns1.empty() || returns2.empty() || returns1.size() != returns2.size()) {
            return 0;
        }

        double average1 = getAverageReturn();
        double average2 = other.getAverageReturn();

        double sum = 0;

        for (size_t i = 0; i < returns1.size(); i++) {
            double difference1 = returns1[i] - average1;
            double difference2 = returns2[i] - average2;

            sum += difference1 * difference2;
        }

        return sum / returns1.size();
    }
    double getCorrelation(Stock& other) {
        vector<double> returns1 = getDailyReturns();
        vector<double> returns2 = other.getDailyReturns();
        
        if (returns1.empty() || returns2.empty() || returns1.size() != returns2.size()) {
            return 0;
        }
        double covarience = getCovariance(other);
        
        double volatility1 = getVolatility();
        double volatility2 = other.getVolatility();

        if (volatility1  == 0 || volatility2 == 0) { 
            return 0;
        }

        return ((covarience) / (volatility1 * volatility2));

    }
    vector<double> getLogReturns() {
        vector<double> returns;
        for(int i = 1; i < prices.size(); i++) {
            double percentage = log(prices[i] / prices[i-1]) ;
            returns.push_back(percentage);
        }
        return returns;
    }

    double getCompoundedReturn() {
        vector<double> returns = getLogReturns();
        double sum = 0;
        for(int i = 0; i < returns.size(); i++) {
            sum += returns[i];
        }
        return (exp(sum) - 1) * 100;
    }


};

int main() {
    Stock apple("AAPL");

    apple.addPrice(100);
    apple.addPrice(105);
    apple.addPrice(102);
    apple.addPrice(110);
    apple.addPrice(115);

    Stock nvidia("NVDA");

    nvidia.addPrice(200);
    nvidia.addPrice(210);
    nvidia.addPrice(204);
    nvidia.addPrice(220);
    nvidia.addPrice(230);



    vector<double> dailyReturns = apple.getDailyReturns();

    for (double r : dailyReturns) {
        cout << r << "%" << endl;
    }

    cout << apple.getTotalReturn() << "%" << endl;
    cout << apple.getAverageReturn() << "%" << endl;
    cout << apple.getVariance() << endl;
    cout << apple.getVolatility() << "%" << endl;
    cout << apple.getAnnualizedVolatility() << "%" << endl;
    cout << apple.getSharpeRatio() << endl;
    cout << apple.getMaxDrawdown() << '%' << endl;
    cout << apple.getCovariance(nvidia) << endl;
    cout << apple.getCorrelation(nvidia) << endl;

    vector<double> getLogReturns = apple.getLogReturns();

    for (double r : getLogReturns) {
        cout << r << "%" << endl;
    }
    cout << apple.getCompoundedReturn() << "%" << endl;

};