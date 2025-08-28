#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <cmath>
#include <cassert>

using namespace std;

// Function to convert a single character digit to decimal integer
int charToDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1; // invalid char
}

// Convert string value from given base (up to base 16 or possibly more) to decimal integer (unsigned long long)
unsigned long long baseToDecimal(const string& val, int base) {
    unsigned long long result = 0;
    for (char c : val) {
        int digit = charToDigit(c);
        assert(digit >= 0 && digit < base); // validate digit
        result = result * base + digit;
    }
    return result;
}

// Structure to hold a root (x, y)
struct Root {
    unsigned long long x;
    unsigned long long y;
};

// Lagrange interpolation for finding f(0) = secret c
// Given k roots (x_i, y_i)
long double lagrangeSecret(const vector<Root>& points, int k) {
    long double secret = 0.0;
    for (int i = 0; i < k; ++i) {
        long double term = points[i].y;
        for (int j = 0; j < k; ++j) {
            if (j != i) {
                term *= -1.0 * points[j].x / (points[i].x - points[j].x);
            }
        }
        secret += term;
    }
    return secret;
}

int main() {
    string filename = "input.json";

    ifstream fin(filename);
    if (!fin) {
        cerr << "Cannot open input file " << filename << endl;
        return 1;
    }

    // Read entire file content into a string
    stringstream buffer;
    buffer << fin.rdbuf();
    string json = buffer.str();

    // Simple parsing (not a full JSON parser) - to extract n, k, and roots:
    // Find n and k
    size_t posKeys = json.find("\"keys\"");
    assert(posKeys != string::npos);

    size_t posN = json.find("\"n\"", posKeys);
    assert(posN != string::npos);
    size_t posNColon = json.find(":", posN);
    size_t posNComma = json.find(",", posNColon);
    int n = stoi(json.substr(posNColon + 1, posNComma - posNColon - 1));

    size_t posK = json.find("\"k\"", posKeys);
    size_t posKColon = json.find(":", posK);
    size_t posKComma = json.find("}", posKColon);
    int k = stoi(json.substr(posKColon + 1, posKComma - posKColon - 1));

    vector<Root> points;

    // Extract roots - keys are integers from 1 to n but not all keys may appear sequentially
    for (int i = 1; i <= n; ++i) {
        string keyStr = "\"" + to_string(i) + "\"";
        size_t posRoot = json.find(keyStr);
        if (posRoot == string::npos) continue;

        size_t posBase = json.find("\"base\"", posRoot);
        size_t posBaseColon = json.find(":", posBase);
        size_t posBaseComma = json.find(",", posBaseColon);
        string baseStr = json.substr(posBaseColon + 1, posBaseComma - posBaseColon - 1);
        baseStr.erase(remove(baseStr.begin(), baseStr.end(), '\"'), baseStr.end());
        int base = stoi(baseStr);

        size_t posValue = json.find("\"value\"", posRoot);
        size_t posValueColon = json.find(":", posValue);
        size_t posValueComma = json.find_first_of(",}", posValueColon);
        string valStr = json.substr(posValueColon + 1, posValueComma - posValueColon - 1);
        valStr.erase(remove(valStr.begin(), valStr.end(), '\"'), valStr.end());

        // Convert y value to decimal
        unsigned long long y_val = baseToDecimal(valStr, base);

        points.push_back({(unsigned long long)i, y_val});
        if ((int)points.size() >= k) break; // stop when we get k points
    }

    // Check we have k points
    assert((int)points.size() == k);

    // Find secret c = f(0)
    long double secret = lagrangeSecret(points, k);

    cout << "Secret c = " << (unsigned long long)(llround(secret)) << endl;

    return 0;
}
