#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Bond {
    std::string bond_id;
    double face_value;
    double coupon_rate;
    double years_to_maturity;
    double yield_to_maturity;
    int frequency;
    int quantity;
};

std::vector<std::string> split_line(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;

    while (std::getline(ss, field, delimiter)) {
        fields.push_back(field);
    }

    return fields;
}

double calculate_bond_price(const Bond& bond) {
    int periods = static_cast<int>(bond.years_to_maturity * bond.frequency);
    double coupon_payment = bond.face_value * bond.coupon_rate / bond.frequency;
    double periodic_yield = bond.yield_to_maturity / bond.frequency;

    double price = 0.0;

    for (int t = 1; t <= periods; ++t) {
        price += coupon_payment / std::pow(1.0 + periodic_yield, t);
    }

    price += bond.face_value / std::pow(1.0 + periodic_yield, periods);

    return price;
}

double calculate_bond_price_with_yield(const Bond& bond, double shocked_yield) {
    int periods = static_cast<int>(bond.years_to_maturity * bond.frequency);
    double coupon_payment = bond.face_value * bond.coupon_rate / bond.frequency;
    double periodic_yield = shocked_yield / bond.frequency;

    double price = 0.0;

    for (int t = 1; t <= periods; ++t) {
        price += coupon_payment / std::pow(1.0 + periodic_yield, t);
    }

    price += bond.face_value / std::pow(1.0 + periodic_yield, periods);

    return price;
}

double calculate_macaulay_duration(const Bond& bond, double price) {
    int periods = static_cast<int>(bond.years_to_maturity * bond.frequency);
    double coupon_payment = bond.face_value * bond.coupon_rate / bond.frequency;
    double periodic_yield = bond.yield_to_maturity / bond.frequency;

    double weighted_present_value = 0.0;

    for (int t = 1; t <= periods; ++t) {
        double cash_flow = coupon_payment;

        if (t == periods) {
            cash_flow += bond.face_value;
        }

        double present_value = cash_flow / std::pow(1.0 + periodic_yield, t);
        double time_in_years = static_cast<double>(t) / bond.frequency;

        weighted_present_value += time_in_years * present_value;
    }

    return weighted_present_value / price;
}

double calculate_modified_duration(const Bond& bond, double macaulay_duration) {
    return macaulay_duration / (1.0 + bond.yield_to_maturity / bond.frequency);
}

std::vector<Bond> read_bonds(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + file_path);
    }

    std::vector<Bond> bonds;
    std::string line;

    std::getline(file, line);

    while (std::getline(file, line)) {
        std::vector<std::string> fields = split_line(line, ',');

        if (fields.size() != 7) {
            continue;
        }

        Bond bond;
        bond.bond_id = fields[0];
        bond.face_value = std::stod(fields[1]);
        bond.coupon_rate = std::stod(fields[2]);
        bond.years_to_maturity = std::stod(fields[3]);
        bond.yield_to_maturity = std::stod(fields[4]);
        bond.frequency = std::stoi(fields[5]);
        bond.quantity = std::stoi(fields[6]);

        bonds.push_back(bond);
    }

    return bonds;
}

int main() {
    try {
        std::vector<Bond> bonds = read_bonds("data/bonds.csv");

        double total_portfolio_value = 0.0;

        double total_value_if_rates_up = 0.0;
        double total_value_if_rates_down = 0.0;

        std::ofstream output_file("outputs/bond_analytics.csv");

output_file << "bond_id,price,quantity,market_value,macaulay_duration,modified_duration,value_if_rates_up_100bp,change_if_rates_up_100bp,value_if_rates_down_100bp,change_if_rates_down_100bp\n";

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Fixed-Income Bond Pricing and Duration Tool\n";
        std::cout << "-------------------------------------------\n";

        for (const Bond& bond : bonds) {
            double price = calculate_bond_price(bond);
            double market_value = price * bond.quantity;
            double macaulay_duration = calculate_macaulay_duration(bond, price);
            double modified_duration = calculate_modified_duration(bond, macaulay_duration);

            double price_if_rates_up = calculate_bond_price_with_yield(bond, bond.yield_to_maturity + 0.01);
double value_if_rates_up = price_if_rates_up * bond.quantity;
double change_if_rates_up = value_if_rates_up - market_value;

double price_if_rates_down = calculate_bond_price_with_yield(bond, bond.yield_to_maturity - 0.01);
double value_if_rates_down = price_if_rates_down * bond.quantity;
double change_if_rates_down = value_if_rates_down - market_value;

            output_file << bond.bond_id << ","
            << price << ","
            << bond.quantity << ","
            << market_value << ","
            << macaulay_duration << ","
            << modified_duration << ","
            << value_if_rates_up << ","
            << change_if_rates_up << ","
            << value_if_rates_down << ","
            << change_if_rates_down << "\n";

            total_portfolio_value += market_value;

            total_value_if_rates_up += value_if_rates_up;
            total_value_if_rates_down += value_if_rates_down;

            std::cout << bond.bond_id
                      << " | Price: $" << price
                      << " | Quantity: " << bond.quantity
                      << " | Market Value: $" << market_value
                      << " | Macaulay Duration: " << macaulay_duration
                      << " | Modified Duration: " << modified_duration
                      << "\n";
        }

        std::cout << "\nTotal Portfolio Value: $" << total_portfolio_value << "\n";

        std::cout << "Value if rates rise 100 bps: $" << total_value_if_rates_up
          << " | Change: $" << total_value_if_rates_up - total_portfolio_value << "\n";

std::cout << "Value if rates fall 100 bps: $" << total_value_if_rates_down
          << " | Change: $" << total_value_if_rates_down - total_portfolio_value << "\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }

    return 0;
}