#include <iostream>
#include <string>
using namespace std;


double averageTemp(double temps[], int size) {
    double total = 0;

    for (int i = 0; i < size; i++) {
        total += temps[i];
    }

    return total / size;
}
class Sensor {
public:
    string name;
    double currentTemp;
    double maxSafeTemp;
};


int main() {
    double batteryTemps[6] = { 21.4, 23.8, 47.2, 22.0, 51.6, 20.9 };

    cout << "SAT-7 BATTERY PACK" << endl;
    cout << "Average battery temperature: "
         << averageTemp(batteryTemps, 6) << " C" << endl;

    Sensor batteryC;
    batteryC.name = "BATT-C";
    batteryC.currentTemp = batteryTemps[2];
    batteryC.maxSafeTemp = 45.0;

    cout << batteryC.name << ": " << batteryC.currentTemp
         << " C  (limit " << batteryC.maxSafeTemp << ")" << endl;

    return 0;
}
