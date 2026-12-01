#include <iostream>
#include <sstream>
#include <stdexcept>
#include <array>
#include <vector>
#include <string>
#include <chrono>
#include <fstream>


struct StockDay {
    std::string date;
    double close;
    long long volume;
};

std::vector<StockDay> load_csv(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Couldn't open a file: " + path);
    }

    std::string line;
    std::getline(file, line);

    std::vector<StockDay> data;
    while (std::getline(file, line)) {
        std::stringstream stream(line);
        std::string field;
        std::vector<std::string> fields;

        while (std::getline(stream, field, ',')) {
            fields.push_back(field);
        }

        if (fields.size() < 6) continue;

        StockDay row;
        row.date = fields[0];
        row.close = std::stod(fields[4]);
        row.volume = std::stoll(fields[5]);
        data.push_back(row);
    }
    return data;

}

double get_average_close(const std::vector<StockDay>& data, std::size_t today_index) {
    double sum = 0.0;
    for (std::size_t j = today_index - 20; j < today_index; ++j) {
    sum += data[j].close;
    }
    return sum / 20.0;
} 

double get_average_volume( const std::vector<StockDay>& data, std::size_t today_index) {
    long long sum = 0;
    for (std::size_t j = today_index - 20; j < today_index; ++j) {
        sum += data[j].volume;
    }
    return static_cast<double>(sum) / 20.0;  
}


int main() {
    const std::string path = 
        R"(C:\Users\user\python\sample_stock.csv)";
    std::vector<StockDay> data = load_csv(path);

    std::size_t test_start = data.size() * 70 / 100;
    std::size_t tested = 0;
    std::size_t correct = 0;

    for (std::size_t i = test_start; i + 1 < data.size(); ++i) {
        double avg_close = get_average_close(data, i);
        double avg_volume = get_average_volume(data, i);

        std::string prediction = "Neutral";
        if (data[i].volume > avg_volume) {
            if (data[i].close > avg_close) {
                prediction = "Bull";
            }
            else if (data[i].close < avg_close) {
                prediction = "Bear";
            }
        }

        std::string actual = "Neutral";
        if (data[i+1].close > data[i].close) {
            actual = "Bull";
        }
        else if (data[i+ 1].close < data[i].close) {
            actual = "Bear";
        }

        ++tested;
        if (prediction == actual) {
            ++correct;
        }
    }
    double accuracy = static_cast<double>(correct) / tested;
    std::cout << "Tested days: " << tested << '\n';
    std::cout << "Technical-rule accuracy: " << accuracy * 100.0 << "%\n";

    return 0;
}

