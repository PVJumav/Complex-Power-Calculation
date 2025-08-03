#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
using namespace std;

struct Complex {
    double real;
    double imag;

    Complex operator*(const Complex& other) const {
        return {
            real * other.real - imag * other.imag,
            real * other.imag + imag * other.real
        };
    }

    Complex conjugate() const {
        return { real, -imag };
    }

    double magnitude() const {
        return sqrt(real * real + imag * imag);
    }
};

Complex parseComplex(const string& input) {
    Complex result;
    char op, i_char;
    stringstream ss(input);
    ss >> result.real >> op >> result.imag >> i_char;

    if (op == '-') result.imag *= -1;
    return result;
}

int main() {
    cout << "Complex Power Calculator\n";

    // Input complex voltage
    cout << "Enter complex voltage (e.g., 230+10i): ";
    string vStr;
    cin >> vStr;
    Complex V = parseComplex(vStr);

    // Input complex current
    cout << "Enter complex current (e.g., 5-2i): ";
    string iStr;
    cin >> iStr;
    Complex I = parseComplex(iStr);

    // Compute complex power: S = V * I_conjugate
    Complex S = V * I.conjugate();

    // Output
    cout << "Complex Power S = " << S.real << " + " << S.imag << "i VA" << endl;
    cout << "Real Power P = " << S.real << " W" << endl;
    cout << "Reactive Power Q = " << S.imag << " VAR" << endl;
    cout << "Apparent Power |S| = " << S.magnitude() << " VA" << endl;

    // Power factor
    double powerFactor = S.real / S.magnitude();
    cout << "Power Factor = " << powerFactor << endl;

    return 0;
}
