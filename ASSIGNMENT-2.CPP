#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;
 
void showMethods() {
    int choice;
    do {
        cout << "\nWATER-SOFTENING METHODS\n"
             << "1. Lime-Soda Process\n"
             << "2. Zeolite Process\n"
             << "3. Ion-Exchange Process\n"
             << "0. Return to main menu\n"
             << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "\nLIME-SODA PROCESS\n"
                     << "Principle: Lime [Ca(OH)2] and soda ash [Na2CO3] react with\n"
                     << "dissolved calcium and magnesium salts to form precipitates\n"
                     << "that can be removed by settling and filtration.\n"
                     << "Advantages: Suitable for large-scale treatment; economical\n"
                     << "for highly hard water; can also reduce some impurities.\n";
                break;
            case 2:
                cout << "\nZEOLITE PROCESS\n"
                     << "Principle: Sodium zeolite exchanges its sodium ions for\n"
                     << "calcium and magnesium ions in hard water. The exhausted bed\n"
                     << "is regenerated using concentrated sodium chloride solution.\n"
                     << "Advantages: Simple operation; compact equipment; produces\n"
                     << "water with low residual hardness; regeneration is convenient.\n";
                break;
            case 3:
                cout << "\nION-EXCHANGE PROCESS\n"
                     << "Principle: Cation-exchange resin replaces positive ions\n"
                     << "with H+ ions, and anion-exchange resin replaces negative ions\n"
                     << "with OH- ions. H+ and OH- combine to form water.\n"
                     << "Advantages: Produces demineralized water; removes dissolved\n"
                     << "ions very effectively; useful for high-pressure boilers.\n";
                break;
            case 0: break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
}
 
int main() {
    cout << "ASSIGNMENT 2: BOILER WATER TREATMENT AND SOFTENING\n";
    cout << "NOTE: The assignment does not specify the chemical salts/anions or\n"
         << "their stoichiometric forms. This calculator therefore uses a clearly\n"
         << "stated simplified estimate, not a complete plant-design calculation.\n\n";
 
    double volumeL, calciumHardness, magnesiumHardness;
    cout << "Enter water volume to be treated (litres): ";
    cin >> volumeL;
    cout << "Enter calcium hardness (mg/L as CaCO3): ";
    cin >> calciumHardness;
    cout << "Enter magnesium hardness (mg/L as CaCO3): ";
    cin >> magnesiumHardness;
 
    if (!cin || volumeL <= 0 || calciumHardness < 0 || magnesiumHardness < 0) {
        cout << "Invalid input. Volume must be positive and hardness values non-negative.\n";
        return 1;
    }
 
    // Simplified textbook estimate: lime as Ca(OH)2 = (CaH + 2*MgH)*74/100.
    // Soda ash as Na2CO3 = (CaH + MgH)*106/100 is shown as a broad estimate.
    // Exact lime-soda demand requires salt identities and temporary/permanent split.
    double limeMgPerL = (calciumHardness + 2.0 * magnesiumHardness) * 74.0 / 100.0;
    double sodaMgPerL = (calciumHardness + magnesiumHardness) * 106.0 / 100.0;
    double limeKg = limeMgPerL * volumeL / 1.0e6;
    double sodaKg = sodaMgPerL * volumeL / 1.0e6;
 
    cout << fixed << setprecision(3);
    cout << "\nEstimated lime requirement [Ca(OH)2] = " << limeKg << " kg\n";
    cout << "Estimated soda ash requirement [Na2CO3] = " << sodaKg << " kg\n";
    cout << "Total estimated chemicals = " << limeKg + sodaKg << " kg\n";
    cout << "\nImportant: For an accurate theoretical result, use the actual salt\n"
         << "composition (for example bicarbonates, chlorides or sulphates) and\n"
         << "the prescribed lime-soda stoichiometric equations from your class notes.\n";
 
    showMethods();
    return 0;
}
