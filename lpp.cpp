#include <iostream>
#include <vector>
#include <cmath>
#include <string>
using namespace std;

// Function to decode a number given in base ⁠ b ⁠ into decimal
long long decodeValue(const string &val, int base) {
    long long num = 0;
    for (size_t i = 0; i < val.size(); i++) {
        int digit = val[i] - '0';
        num = num * base + digit;
    }
    return num;
}

// Function for Lagrange interpolation at x=0
long long lagrangeInterpolation(const vector<pair<long long,long long> > &points, int k) {
    long long secret = 0;
    for (int i = 0; i < k; i++) {
        long double num = 1, den = 1;
        for (int j = 0; j < k; j++) {
            if (i != j) {
                num *= (0 - points[j].first);
                den *= (points[i].first - points[j].first);
            }
        }
        long double term = (points[i].second * (num / den));
        secret += term;
    }
    return (long long)round(secret);
}

int main() {
    // 🔹 Hardcoded test case
    int n = 4, k = 3;
    int shareCount = 4;

    vector<tuple<long long,int,string>> rawShares = {
        {1, 10, "4"},
        {2, 2, "111"},
        {3, 10, "12"},
        {6, 4, "213"}
    };

    vector<pair<long long,long long>> shares;

    // Decode shares
    for (int i = 0; i < shareCount; i++) {
        long long x = get<0>(rawShares[i]);
        int base = get<1>(rawShares[i]);
        string value = get<2>(rawShares[i]);

        long long y = decodeValue(value, base);
        shares.push_back(make_pair(x, y));
    }

    // Take first k shares for reconstruction
    vector<pair<long long,long long>> subset;
    for (int i = 0; i < k; i++) subset.push_back(shares[i]);

    long long secret = lagrangeInterpolation(subset, k);

    // Verify shares
    vector<long long> corrupted;
    for (size_t si = 0; si < shares.size(); si++) {
        long long x = shares[si].first;
        long double fx = 0;
        for (int i = 0; i < k; i++) {
            long double num = 1, den = 1;
            for (int j = 0; j < k; j++) {
                if (i != j) {
                    num *= (x - subset[j].first);
                    den *= (subset[i].first - subset[j].first);
                }
            }
            fx += (subset[i].second * (num / den));
        }
        if ((long long)round(fx) != shares[si].second) {
            corrupted.push_back(shares[si].first);
        }
    }

    // Output
    cout << "Decoded Shares:\n";
    for (size_t i = 0; i < shares.size(); i++) {
        cout << "(" << shares[i].first << ", " << shares[i].second << ")\n";
    }

    cout << "\nReconstructed Secret: " << secret << "\n";

    if (corrupted.empty()) {
        cout << "No corrupted shares detected.\n";
    } else {
        cout << "Corrupted shares at x = ";
        for (size_t i = 0; i < corrupted.size(); i++) cout << corrupted[i] << " ";
        cout << "\n";
    }

    return 0;
}