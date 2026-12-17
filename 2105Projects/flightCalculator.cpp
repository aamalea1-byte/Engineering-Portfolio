#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const double EARTH_RADIUS = 3958.8;
const double PLANE_SPEED = 500.0;
const double PI = 3.14159265358979323846;
const double DEGREES_TO_RADIANS = PI / 180.0;

double haversine(double lat1, double long1,
                 double lat2, double long2,
                 double radius);

double getFlightTime(double lat1, double long1,
                     double lat2, double long2);

int getUserChoice(int numberOfOptions);

int main()
{
    vector<string> locationNames = {
        "Miami Beach, FL, USA",
        "Fargo, ND, USA",
        "Idaho City, ID, USA",
        "Charlotte, NC, USA",
        "New York City, NY, USA",
        "Los Angeles, CA, USA",
        "Seattle, WA, USA",
        "Chicago, IL, USA",
        "Denver, CO, USA",
        "Dallas, TX, USA"
        };

    vector<double> latitudes = {
        25.793449,
        46.877186,
        43.828850,
        35.227085,
        40.712776,
        34.052235,
        47.606209,
        41.878113,
        39.739235,
        32.776665
    };

    vector<double> longitudes = {
        -80.139198,
        -96.789803,
        -115.837860,
        -80.843124,
        -74.005974,
        -118.243683,
        -122.332069,
        -87.629799,
        -104.990250,
        -96.796989
    };
const int NUMBER_OF_LOCATIONS = locationNames.size();

    cout << "Welcome to the Flight Time Calculator!" << endl;
    cout << "This program calculates the approximate flight time" << endl;
    cout << "between two GPS locations." << endl << endl;
cout << "Choose a departure location:" << endl;

    for (int i = 0; i < NUMBER_OF_LOCATIONS; i++)
    {
        cout << i + 1 << ". "
             << locationNames[i] << "  "
             << latitudes[i] << "  "
             << longitudes[i] << endl;
    }

    int departureChoice = getUserChoice(NUMBER_OF_LOCATIONS);
 int departureIndex = departureChoice - 1;

    cout << endl;
    cout << "Departure location: "
         << locationNames[departureIndex] << endl
         << endl;
vector<int> destinationIndexes;

    cout << "Choose a destination location:" << endl;

    int displayNumber = 1;

    for (int i = 0; i < NUMBER_OF_LOCATIONS; i++)
    {
        if (i != departureIndex)
        {
            cout << displayNumber << ". "
                 << locationNames[i] << "  "
                 << latitudes[i] << "  "
                 << longitudes[i] << endl;

            destinationIndexes.push_back(i);

            displayNumber++;
        }
    }
int numberOfDestinations = destinationIndexes.size();

    int destinationChoice = getUserChoice(numberOfDestinations);
int destinationIndex =
        destinationIndexes[destinationChoice - 1];

    cout << endl;
double distance = haversine(
        latitudes[departureIndex],
        longitudes[departureIndex],
        latitudes[destinationIndex],
        longitudes[destinationIndex],
        EARTH_RADIUS
    );
    double flightTime = getFlightTime(
        latitudes[departureIndex],
        longitudes[departureIndex],
        latitudes[destinationIndex],
        longitudes[destinationIndex]
    );

    cout << fixed << setprecision(2);

    cout << "Departure: "
         << locationNames[departureIndex] << endl;

    cout << "Destination: "
         << locationNames[destinationIndex] << endl;

    cout << "Distance: "
         << distance << " miles" << endl;

    cout << "Plane speed: "
         << PLANE_SPEED << " mph" << endl;

    cout << "Approximate flight time: "
         << flightTime << " hours" << endl;

    return 0;
}
double haversine(double lat1, double long1,
                 double lat2, double long2,
                 double radius)
{
    lat1 = lat1 * DEGREES_TO_RADIANS;
    long1 = long1 * DEGREES_TO_RADIANS;
    lat2 = lat2 * DEGREES_TO_RADIANS;
    long2 = long2 * DEGREES_TO_RADIANS;

    double latitudeDifference = lat2 - lat1;
    double longitudeDifference = long2 - long1;
double a =
        pow(sin(latitudeDifference / 2), 2)
        +
        cos(lat1)
        * cos(lat2)
        * pow(sin(longitudeDifference / 2), 2);

    double distance =
        2
        * radius
        * asin(sqrt(a));

    return distance;
}
double getFlightTime(double lat1, double long1,
                     double lat2, double long2)
{
    double distance = haversine(
        lat1,
        long1,
        lat2,
        long2,
        EARTH_RADIUS
    );

    double flightTime = distance / PLANE_SPEED;

    return flightTime;
}
int getUserChoice(int numberOfOptions)
{
    string userInput;
    int choice = 0;

    while (choice < 1 || choice > numberOfOptions)
    {
        cout << endl;
        cout << "Enter your selection: ";

        getline(cin, userInput);
choice = atoi(userInput.c_str());

        if (choice < 1 || choice > numberOfOptions)
        {
            cout << "Invalid selection. Please choose a number from 1 to "
                 << numberOfOptions << "." << endl;
        }
    }

    return choice;
}