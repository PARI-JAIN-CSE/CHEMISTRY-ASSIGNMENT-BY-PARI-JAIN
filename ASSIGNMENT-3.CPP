#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
 
double calculateVI(double U, double L, double H) {
    // ASTM D2270 equation for VI <= 100.
    return ((L - U) / (L - H)) * 100.0;
}
 
int main() {
    cout << "ASSIGNMENT 3: LUBRICANT PROPERTY CALCULATOR\n";
    cout << "Kinematic viscosity is entered in mm^2/s (cSt).\n";
    double v40, v100, flashPoint, firePoint, cloudPoint, pourPoint;
    cout << "Enter kinematic viscosity at 40 C (cSt): ";
    cin >> v40;
    cout << "Enter kinematic viscosity at 100 C (cSt): ";
    cin >> v100;
    if (!cin || v40 <= 0 || v100 <= 0) {
        cout << "Invalid viscosity. Both values must be positive.\n";
        return 1;
    }
 
    cout << "Viscosity ratio (v40 / v100) = " << fixed << setprecision(3)
         << v40 / v100 << "\n";
 
    cout << "\nASTM D2270 reference values are needed for an exact VI calculation.\n"
         << "Enter L and H from the standard VI reference table for this v100 value.\n"
         << "L = viscosity at 40 C of VI 0 reference oil; H = viscosity at 40 C\n"
         << "of VI 100 reference oil, both at the same 100 C viscosity.\n";
    double L, H;
    cout << "Enter tabulated L value (cSt): ";
    cin >> L;
    cout << "Enter tabulated H value (cSt): ";
    cin >> H;
    if (!cin || L <= H || H <= 0) {
        cout << "Invalid table values. Require L > H > 0.\n";
        return 1;
    }
    double vi = calculateVI(v40, L, H);
    cout << "Calculated viscosity index (VI, equation for VI <= 100) = "
         << setprecision(2) << vi << "\n";
    if (vi > 100)
        cout << "This result is above 100; use the ASTM D2270 high-VI equation/table for an official VI.\n";
 
    cout << "\nEnter flash point (C): ";
    cin >> flashPoint;
    cout << "Enter fire point (C): ";
    cin >> firePoint;
    cout << "Enter cloud point (C): ";
    cin >> cloudPoint;
    cout << "Enter pour point (C): ";
    cin >> pourPoint;
    if (!cin) {
        cout << "Invalid temperature input.\n";
        return 1;
    }
 
    cout << "\nFlash point = " << flashPoint << " C\n";
    cout << "Fire point = " << firePoint << " C\n";
    cout << "Cloud point = " << cloudPoint << " C\n";
    cout << "Pour point = " << pourPoint << " C\n";
    cout << (firePoint > flashPoint
             ? "Check: Fire point is higher than flash point (expected).\n"
             : "Check: Fire point is not higher than flash point; verify the entered data.\n");
 
    cout << "\nCOMPARISON OF TWO LUBRICANTS\n";
    double vi1, vi2;
    cout << "Enter VI of lubricant 1: "; cin >> vi1;
    cout << "Enter VI of lubricant 2: "; cin >> vi2;
    if (!cin) return 1;
    if (vi1 > vi2) cout << "Lubricant 1 has the higher viscosity index.\n";
    else if (vi2 > vi1) cout << "Lubricant 2 has the higher viscosity index.\n";
    else cout << "Both lubricants have equal viscosity index.\n";
    return 0;
}
