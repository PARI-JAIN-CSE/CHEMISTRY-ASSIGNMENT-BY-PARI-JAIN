#include <iostream>
#include <iomanip>
using namespace std;
 
int main() {
    cout << "ASSIGNMENT 7: BEER-LAMBERT LAW CALCULATOR\n";
    cout << "Beer-Lambert law: A = epsilon * c * l\n";
    double absorbance, epsilon, pathLength;
    cout << "Enter absorbance (A): ";
    cin >> absorbance;
    cout << "Enter molar absorptivity epsilon (L mol^-1 cm^-1): ";
    cin >> epsilon;
    cout << "Enter path length (cm): ";
    cin >> pathLength;
 
    if (!cin || absorbance < 0 || epsilon <= 0 || pathLength <= 0) {
        cout << "Invalid input. Absorbance must be non-negative; epsilon and path length must be positive.\n";
        return 1;
    }
 
    double concentration = absorbance / (epsilon * pathLength);
    cout << fixed << setprecision(8);
    cout << "Concentration = " << concentration << " mol/L\n";
    return 0;
}
