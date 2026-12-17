#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
 
struct Orbital { int n, capacity; char sub; };
const vector<Orbital> order = {
    {1,2,'s'}, {2,2,'s'}, {2,6,'p'}, {3,2,'s'}, {3,6,'p'},
    {4,2,'s'}, {3,10,'d'}, {4,6,'p'}, {5,2,'s'}, {4,10,'d'},
    {5,6,'p'}, {6,2,'s'}, {4,14,'f'}, {5,10,'d'}, {6,6,'p'},
    {7,2,'s'}, {5,14,'f'}, {6,10,'d'}, {7,6,'p'}
};
 
struct Element { int z; string symbol, name; };
const Element first20[] = {
    {1,"H","Hydrogen"},{2,"He","Helium"},{3,"Li","Lithium"},{4,"Be","Beryllium"},
    {5,"B","Boron"},{6,"C","Carbon"},{7,"N","Nitrogen"},{8,"O","Oxygen"},
    {9,"F","Fluorine"},{10,"Ne","Neon"},{11,"Na","Sodium"},{12,"Mg","Magnesium"},
    {13,"Al","Aluminium"},{14,"Si","Silicon"},{15,"P","Phosphorus"},{16,"S","Sulfur"},
    {17,"Cl","Chlorine"},{18,"Ar","Argon"},{19,"K","Potassium"},{20,"Ca","Calcium"}
};
 
string configFor(int z) {
    vector<int> occ(order.size(), 0);
    int remaining = z;
    for (size_t i = 0; i < order.size() && remaining > 0; ++i) {
        int take = min(remaining, order[i].capacity);
        occ[i] = take;
        remaining -= take;
    }
    // Common Aufbau exceptions included in introductory configurations.
    if (z == 24) { // Chromium: [Ar] 3d5 4s1
        for (size_t i=0;i<order.size();++i) {
            if (order[i].n==4 && order[i].sub=='s') occ[i]=1;
            if (order[i].n==3 && order[i].sub=='d') occ[i]=5;
        }
    }
    if (z == 29) { // Copper: [Ar] 3d10 4s1
        for (size_t i=0;i<order.size();++i) {
            if (order[i].n==4 && order[i].sub=='s') occ[i]=1;
            if (order[i].n==3 && order[i].sub=='d') occ[i]=10;
        }
    }
    string result;
    for (size_t i=0;i<order.size();++i) {
        if (occ[i] > 0) {
            if (!result.empty()) result += " ";
            result += to_string(order[i].n) + string(1,order[i].sub) + "^" + to_string(occ[i]);
        }
    }
    return result;
}
 
int main() {
    cout << "ASSIGNMENT 5: ELECTRONIC CONFIGURATION AND PERIODIC PROPERTIES\n";
    int z;
    cout << "Enter atomic number (1-118): ";
    cin >> z;
    if (!cin || z < 1 || z > 118) {
        cout << "Invalid atomic number. Enter a value from 1 to 118.\n";
        return 1;
    }
 
    string config = configFor(z);
    int period = 1, lastN = 1;
    char block = 's';
    for (const auto &o : order) {
        if (o.n > lastN && config.find(to_string(o.n) + string(1,o.sub) + "^") != string::npos)
            lastN = o.n;
    }
    // Period is determined from the highest principal shell occupied.
    period = lastN;
    // Block from the final occupied subshell in the Aufbau sequence.
    for (const auto &o : order) {
        string token = to_string(o.n) + string(1,o.sub) + "^";
        if (config.find(token) != string::npos) block = o.sub;
    }
 
    int valence = 0;
    // For representative elements, count electrons in the outermost shell.
    // For d/f-block elements, count the outer s and the immediately inner d/f electrons.
    if (block == 's' || block == 'p') {
        for (const auto &o : order) if (o.n == period) {
            string token = to_string(o.n) + string(1,o.sub) + "^";
            size_t pos = config.find(token);
            if (pos != string::npos) {
                size_t start = pos + token.size();
                size_t end = config.find(' ', start);
                valence += stoi(config.substr(start, end-start));
            }
        }
    } else {
        // Simple valence-electron convention for transition/inner-transition elements.
        for (const auto &o : order) {
            if ((o.n == period && o.sub == 's') ||
                (block == 'd' && o.n == period-1 && o.sub == 'd') ||
                (block == 'f' && o.n == period-2 && o.sub == 'f')) {
                string token = to_string(o.n) + string(1,o.sub) + "^";
                size_t pos = config.find(token);
                if (pos != string::npos) {
                    size_t start = pos + token.size();
                    size_t end = config.find(' ', start);
                    valence += stoi(config.substr(start, end-start));
                }
            }
        }
    }
 
    cout << "\nElectronic configuration: " << config << "\n";
    cout << "Period: " << period << "\n";
    cout << "Block: " << block << "-block\n";
    cout << "Valence electrons (common introductory convention): " << valence << "\n";
    if (block == 'd') cout << "Classification: Transition element\n";
    else if (block == 'f') cout << "Classification: Inner-transition element\n";
    else cout << "Classification: Representative element\n";
 
    cout << "\nDATABASE: FIRST 20 ELEMENTS\n";
    cout << "Atomic No.  Symbol  Element       Configuration                 Valence e-\n";
    for (const auto &e : first20) {
        string c = configFor(e.z);
        int ve = (e.z == 2) ? 2 : 0;
        if (e.z != 2) {
            // For first 20, valence electrons are the electrons in the highest shell.
            int highest = (e.z <= 2 ? 1 : (e.z <= 10 ? 2 : (e.z <= 18 ? 3 : 4)));
            for (const auto &o : order) if (o.n == highest) {
                string token = to_string(o.n) + string(1,o.sub) + "^";
                size_t pos = c.find(token);
                if (pos != string::npos) {
                    size_t start = pos + token.size();
                    size_t end = c.find(' ', start);
                    ve += stoi(c.substr(start, end-start));
                }
            }
        }
        cout.width(10); cout << left << e.z;
        cout.width(8); cout << left << e.symbol;
        cout.width(14); cout << left << e.name;
        cout.width(30); cout << left << c;
        cout << ve << "\n";
    }
    cout << "\nNote: This is an Aufbau-based educational program. A few known exceptions\n"
         << "are not included; transition/inner-transition valence conventions can vary.\n";
    return 0;
}
