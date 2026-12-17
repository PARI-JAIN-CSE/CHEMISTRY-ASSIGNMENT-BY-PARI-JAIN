#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;
 
struct Polymer {
    string name, type, monomers, properties, applications;
    bool biodegradable;
};
 
string normalize(string s) {
    string out;
    for (char c : s) if (isalnum(static_cast<unsigned char>(c)))
        out += static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return out;
}
 
int main() {
    const Polymer p[] = {
        {"PVC", "Thermoplastic", "Vinyl chloride", "Rigid or flexible; good chemical and electrical resistance; durable.",
         "Pipes, cable insulation, flooring, fittings.", false},
        {"PMMA (Acrylic)", "Thermoplastic", "Methyl methacrylate", "Transparent, lightweight, weather-resistant and rigid.",
         "Aircraft windows, lenses, signs, transparent panels.", false},
        {"Teflon (PTFE)", "Thermoplastic", "Tetrafluoroethylene", "Excellent chemical resistance; low friction; heat-resistant; non-stick.",
         "Chemical linings, seals, bearings, non-stick coatings.", false},
        {"Nylon-6", "Thermoplastic", "Caprolactam", "Strong, tough, abrasion-resistant and good wear properties.",
         "Textile fibres, gears, bearings, engineering components.", false},
        {"Nylon-6,6", "Thermoplastic", "Hexamethylenediamine and adipic acid", "Strong, stiff, abrasion-resistant and heat-resistant.",
         "Tyre cords, textiles, gears, electrical components.", false},
        {"Polyester (PET)", "Thermoplastic (common PET)", "Ethylene glycol and terephthalic acid", "Strong, lightweight, transparent in some forms and good moisture barrier.",
         "Textile fibres, packaging bottles, films.", false},
        {"Phenol-formaldehyde resin (Bakelite)", "Thermosetting", "Phenol and formaldehyde", "Hard, rigid, heat-resistant and good electrical insulator.",
         "Switches, plugs, handles, laminates.", false},
        {"Urea-formaldehyde resin", "Thermosetting", "Urea and formaldehyde", "Hard, rigid, good surface finish and electrical insulating properties.",
         "Plywood adhesives, particle boards, electrical fittings.", false},
        {"Buna-N (NBR)", "Elastomer (synthetic rubber)", "1,3-butadiene and acrylonitrile", "Oil- and fuel-resistant; flexible and abrasion-resistant.",
         "Oil seals, fuel hoses, gaskets, gloves.", false},
        {"Buna-S (SBR)", "Elastomer (synthetic rubber)", "1,3-butadiene and styrene", "Good abrasion resistance, toughness and ageing resistance.",
         "Tyres, footwear soles, conveyor belts.", false},
        {"Polylactic acid (PLA)", "Biodegradable thermoplastic", "Lactic acid (usually produced via lactide)", "Biodegradable under suitable industrial composting conditions; transparent and rigid.",
         "Compostable packaging, disposable items, 3D-printing filament.", true},
        {"PHB", "Biodegradable thermoplastic polyester", "3-hydroxybutyrate units (biologically produced)", "Biodegradable and biocompatible; relatively brittle.",
         "Biomedical materials, packaging and agricultural films.", true}
    };
 
    cout << "ASSIGNMENT 4: POLYMER IDENTIFICATION SYSTEM\n";
    cout << "Available polymers:\n";
    for (const auto &x : p) cout << " - " << x.name << (x.biodegradable ? " [Biodegradable]\n" : "\n");
    cout << "\nEnter a polymer name (example: PVC, Nylon-6,6, PLA): ";
    string input;
    getline(cin >> ws, input);
    string key = normalize(input);
 
    bool found = false;
    for (const auto &x : p) {
        if (normalize(x.name) == key ||
            (key == "nylon66" && normalize(x.name) == "nylon66") ||
            (key == "nylon6" && normalize(x.name) == "nylon6") ||
            (key == "ptfe" && normalize(x.name) == "teflonptfe") ||
            (key == "pet" && normalize(x.name) == "polyesterpet") ||
            (key == "bakelite" && normalize(x.name) == "phenolformaldehyderesinbakelite") ||
            (key == "nitrilerubber" && normalize(x.name) == "bunanbr") ||
            (key == "sbr" && normalize(x.name) == "bunasbr")) {
            cout << "\nPolymer: " << x.name
                 << "\nClassification: " << x.type
                 << "\nMonomer(s): " << x.monomers
                 << "\nImportant properties: " << x.properties
                 << "\nEngineering applications: " << x.applications
                 << "\nBiodegradable: " << (x.biodegradable ? "Yes (under suitable conditions)" : "Not generally classified as biodegradable")
                 << "\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "Polymer not found. Please enter a name from the displayed list.\n";
    return 0;
}
