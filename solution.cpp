#include <bits/stdc++.h>
using namespace std;

// Custom base decoder (supports base 2–36 safely)
long long decodeValue(const string &val, int base) {
    long long result = 0;
    for (char c : val) {
        int digit;
        if (c >= '0' && c <= '9') digit = c - '0';
        else if (c >= 'a' && c <= 'z') digit = 10 + (c - 'a');
        else if (c >= 'A' && c <= 'Z') digit = 10 + (c - 'A');
        else throw invalid_argument("Invalid character in value");

        if (digit >= base) throw invalid_argument("Digit out of range for base");
        result = result * base + digit;
    }
    return result;
}

// Lagrange interpolation at x=0 → gives constant term c
long long lagrangeConstant(const vector<pair<long long,long long>> &points) {
    long double result = 0.0;
    int k = points.size();

    for (int i = 0; i < k; i++) {
        long double xi = points[i].first;
        long double yi = points[i].second;
        long double term = yi;

        for (int j = 0; j < k; j++) {
            if (i != j) {
                long double xj = points[j].first;
                term *= (0.0 - xj) / (xi - xj);
            }
        }
        result += term;
    }
    return llround(result); // round to nearest integer
}

int main(int argc, char* argv[]) {
    // Default file = sol.json
    string filename;
    if (argc < 2) {
        filename = "sol.json";
        cout << "No file specified. Using default: " << filename << endl;
    } else {
        filename = argv[1];
    }

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Could not open " << filename << endl;
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    string json = buffer.str();

    // Regex to extract entries like "1": { "base": "10", "value": "123" }
    regex entryRegex("\"(\\d+)\"\\s*:\\s*\\{\\s*\"base\":\\s*\"(\\d+)\",\\s*\"value\":\\s*\"([0-9a-zA-Z]+)\"\\s*\\}");
    vector<pair<long long,long long>> points;

    for (auto it = sregex_iterator(json.begin(), json.end(), entryRegex);
         it != sregex_iterator(); ++it) {
        smatch m = *it;
        long long x = stoll(m[1].str());
        int base = stoi(m[2].str());
        string val = m[3].str();
        long long y = decodeValue(val, base);
        points.push_back({x, y});
    }

    // Extract k
    regex kRegex("\"k\"\\s*:\\s*(\\d+)");
    smatch km;
    regex_search(json, km, kRegex);
    int k = stoi(km[1].str());

    sort(points.begin(), points.end());

    if (points.size() < k) {
        cerr << "Not enough points in file to solve polynomial" << endl;
        return 1;
    }

    vector<pair<long long,long long>> subset(points.begin(), points.begin() + k);

    long long c = lagrangeConstant(subset);
    cout << "File: " << filename << " -> Secret c = " << c << endl;

    return 0;
}
