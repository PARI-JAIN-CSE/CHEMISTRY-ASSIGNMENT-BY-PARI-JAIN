#include <iostream>
#include <iomanip>
using namespace std;
 
int main() {
    cout << "ASSIGNMENT 6: WAVELENGTH TO FREQUENCY AND WAVENUMBER\n";
    const double c = 2.99792458e8; // speed of light in m/s
    double wavelengthUm;
    cout << "Enter wavelength in micrometres (um): ";
    cin >> wavelengthUm;
    if (!cin || wavelengthUm <= 0) {
        cout << "Invalid wavelength. It must be greater than zero.\n";
        return 1;
    }
 
    double wavelengthM = wavelengthUm * 1.0e-6;
    double frequency = c / wavelengthM;       // Hz
    double wavenumber = 1.0 / (wavelengthUm * 1.0e-4); // cm^-1
 
    cout << scientific << setprecision(6);
    cout << "Frequency = " << frequency << " Hz\n";
    cout << fixed << setprecision(2);
    cout << "Wavenumber = " << wavenumber << " cm^-1\n";
    return 0;
}
