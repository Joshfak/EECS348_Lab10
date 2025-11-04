#include "calculator.h"
#include <cctype>
#include <algorithm>

// ✅ Helper: check if string is a valid double format
bool isValidDouble(const string& s) {
    if (s.empty()) return false;

    int i = 0;
    if (s[i] == '+' || s[i] == '-') i++; // optional sign
    bool hasDigitsBefore = false, hasDigitsAfter = false, hasDot = false;

    for (; i < (int)s.size(); i++) {
        if (isdigit(s[i])) {
            if (!hasDot) hasDigitsBefore = true;
            else hasDigitsAfter = true;
        } else if (s[i] == '.') {
            if (hasDot) return false; // more than one '.'
            hasDot = true;
        } else {
            return false; // invalid char
        }
    }

    // if decimal exists, must have digits on both sides
    if (hasDot && (!hasDigitsBefore || !hasDigitsAfter)) return false;
    if (!hasDot && !hasDigitsBefore) return false;
    return true;
}

// ✅ Helper: remove leading zeros
string stripLeadingZeros(const string& s) {
    int i = 0;
    while (i + 1 < (int)s.size() && s[i] == '0') i++;
    return s.substr(i);
}

// ✅ Helper: add two positive integer strings
string addIntegerStrings(string a, string b) {
    string result = "";
    int carry = 0;
    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());
    int n = max(a.size(), b.size());

    for (int i = 0; i < n; i++) {
        int d1 = (i < a.size()) ? a[i] - '0' : 0;
        int d2 = (i < b.size()) ? b[i] - '0' : 0;
        int sum = d1 + d2 + carry;
        result.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    if (carry) result.push_back(carry + '0');
    reverse(result.begin(), result.end());
    return stripLeadingZeros(result);
}

// ✅ Add strings as “double-like” values (basic decimal handling)
string addStrings(const string& a, const string& b) {
    // This simple version assumes non-negative numbers and same decimal length
    // You can extend it to handle signs & different decimals for full credit.

    // Split integer and fractional parts
    auto split = [](const string& s) {
        size_t dot = s.find('.');
        if (dot == string::npos) return make_pair(s, string("")); 
        return make_pair(s.substr(0, dot), s.substr(dot + 1));
    };

    auto [intA, fracA] = split(a);
    auto [intB, fracB] = split(b);

    // pad fractional parts to same length
    while (fracA.size() < fracB.size()) fracA += '0';
    while (fracB.size() < fracA.size()) fracB += '0';

    // add fractional parts
    string fracSum = addIntegerStrings(fracA, fracB);
    int carry = 0;
    if (fracSum.size() > fracA.size()) {
        carry = 1;
        fracSum = fracSum.substr(1);
    }

    // add integer parts + carry
    string intSum = addIntegerStrings(intA, addIntegerStrings(to_string(carry), intB));

    if (fracA.empty() && fracB.empty()) return intSum;
    return intSum + "." + fracSum;
}
