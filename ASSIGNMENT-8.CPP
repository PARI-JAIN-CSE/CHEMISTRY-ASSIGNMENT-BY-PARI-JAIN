#include <iostream>
#include <iomanip>
using namespace std;
 
int main() {
    cout << "ASSIGNMENT 8: IR FUNCTIONAL GROUP IDENTIFICATION\n";
    cout << "Enter IR absorption peak / wavenumber (cm^-1): ";
    double peak;
    cin >> peak;
    if (!cin || peak <= 0) {
        cout << "Invalid wavenumber. Enter a positive value.\n";
        return 1;
    }
 
    cout << fixed << setprecision(1);
    cout << "\nPeak: " << peak << " cm^-1\n";
    bool found = false;
 
    // The program uses the ranges supplied in the assignment sheet.
    if (peak >= 1690 && peak <= 1710) {
        cout << "Probable functional group: C=O (carbonyl group; assignment gives 1700 cm^-1).\n";
        found = true;
    }
    if (peak >= 3200 && peak <= 3600) {
        cout << "Probable functional group: O-H (hydroxyl group).\n";
        found = true;
    }
    if (peak >= 2850 && peak <= 3000) {
        cout << "Probable functional group: C-H (alkane C-H stretching region).\n";
        found = true;
    }
    if (!found) {
        cout << "No match in the sample ranges provided in the assignment.\n";
        cout << "This simple program only checks the listed ranges; real IR interpretation\n"
             << "uses additional ranges and the full spectrum.\n";
    }
    return 0;
}
