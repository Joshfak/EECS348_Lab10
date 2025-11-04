#include <iostream>
#include <fstream>
#include <string>
#include "calculator.h"
using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./main <filename>\n";
        return 1;
    }

    ifstream file(argv[1]);
    if (!file) {
        cout << "Error opening file.\n";
        return 1;
    }

    string a, b;
    while (file >> a >> b) {
        if (isValidDouble(a) && isValidDouble(b)) {
            string sum = addStrings(a, b);
            cout << a << " + " << b << " = " << sum << endl;
        } else {
            cout << "Invalid number(s): " << a << " , " << b << endl;
        }
    }

    file.close();
    return 0;
}
