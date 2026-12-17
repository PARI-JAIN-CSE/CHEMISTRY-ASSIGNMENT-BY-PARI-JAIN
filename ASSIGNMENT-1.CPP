#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;
 
int main() {
    cout << "ASSIGNMENT 1: WATER ANALYSIS AND HARDNESS CALCULATION\n";
    double sampleVolume, edtaVolume, edtaMolarity;
    cout << "Enter water sample volume (mL): ";
    cin >> sampleVolume;
    cout << "Enter EDTA volume consumed (mL): ";
    cin >> edtaVolume;
    cout << "Enter EDTA molarity (mol/L): ";
    cin >> edtaMolarity;
 
    if (!cin || sampleVolume <= 0 || edtaVolume < 0 || edtaMolarity < 0) {
        cout << "Invalid input. Sample volume must be positive; other values cannot be negative.\n";
        return 1;
    }
 
    // Given formula: hardness (mg/L as CaCO3) = V * M * 100000 / S
    double hardness = edtaVolume * edtaMolarity * 100000.0 / sampleVolume;
    cout << fixed << setprecision(2);
    cout << "\nTotal hardness = " << hardness << " mg/L (ppm) as CaCO3\n";
 
    cout << "Water category: ";
    if (hardness < 60) cout << "Soft water\n";
    else if (hardness < 120) cout << "Moderately hard water\n";
    else if (hardness < 180) cout << "Hard water\n";
    else cout << "Very hard water\n";
 
    cout << "\nTEMPORARY AND PERMANENT HARDNESS CONTRIBUTION\n";
    double temporaryHardness, permanentHardness;
    cout << "Enter temporary hardness (mg/L as CaCO3): ";
    cin >> temporaryHardness;
    cout << "Enter permanent hardness (mg/L as CaCO3): ";
    cin >> permanentHardness;
 
    if (!cin || temporaryHardness < 0 || permanentHardness < 0 ||
        temporaryHardness + permanentHardness <= 0) {
        cout << "Invalid values. Both values must be non-negative and their sum must be above zero.\n";
        return 1;
    }
 
    double total = temporaryHardness + permanentHardness;
    cout << "Temporary hardness contribution = "
         << temporaryHardness / total * 100.0 << "%\n";
    cout << "Permanent hardness contribution = "
         << permanentHardness / total * 100.0 << "%\n";
    return 0;
}
