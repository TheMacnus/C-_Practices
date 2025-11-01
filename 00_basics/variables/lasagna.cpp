#include <iostream>
#include <unistd.h>
using namespace std;

/* remainingOvenTime returns the remaining
   minutes based on the actual minutes already in the oven.
*/
int remainingOvenTime(int neededBakeTime, int timeSpendInOven) {
    // TODO: Calculate and return the remaining in the oven based on the time
    // the lasagna has already been there.
    int remainingTime = timeSpendInOven - neededBakeTime;

    return remainingTime;
}

/* preparationTime returns an estimate of the preparation time based on the
   number of layers and the necessary time per layer.
*/
int preparationTime(int numberOfLayers) {
    // TODO: Calculate and return the preparation time with the
    // `numberOfLayers`.
    int timePerLayer = 2;
    return timePerLayer * numberOfLayers;
    
}

// elapsedTime calculates the total time spent to create and bake the lasagna so
// far.
int elapsedTime(int numberOfLayers, int actualMinutesInOven) {
    // TODO: Calculate and return the total time so far.
    int timePerLayer = 2;
    int preparationTime = numberOfLayers * timePerLayer;
    
    return preparationTime + actualMinutesInOven;
}

int main() {
    int neededBakeTime=-1;
    int layers=-1;
    int timeInOven=0;
    int decision;
        sleep(2);
        cout << "Welcome to the Lasagna Helper!" << endl;
        cout << "------------------------------" << endl;

    

    while (neededBakeTime != 0 && layers != 0)
    {
        cout << "insert time: ";
        

        while (true)
        {
        if (!(cin >> neededBakeTime))
        {
                cin.clear(); // Clear the error flag
                cin.ignore(10000, '\n'); // Discard invalid input
                cout << "Invalid input. Please enter a valid number for time: ";
                continue;
        }
            
        if (neededBakeTime == 0) {
            cout << "No time inserted." << endl;
            cout << "Goodbye!";
            return 0;
        }if (neededBakeTime < 0) {
            cout << "Invalid time." << endl;
            cout << "insert time: ";
            continue;
        }
        break;

        }
        
        cout << " minutes" << endl;
        sleep(2);

        cout << "Lasagna cooking time: " << neededBakeTime << " minutes" << endl;
        sleep(2);

        cout << "insert number of layers: ";
        
        while (true)
        {
        if (! (cin >> layers)) {
            cin.clear(); // Clear the error flag
            cin.ignore(10000, '\n'); // Discard invalid input
            cout << "Invalid input. Please enter a valid number for layers: ";
            continue;
        }
            
        if (layers == 0) {
            cout << "No layers inserted." << endl;
            cout << "Goodbye!" << endl;
            return 0;
        }if (layers > 100)
        {
            cout << "Too many layers inserted." << endl;
            cout << "insert number of layers: ";
            continue;
        }
        if (layers < 0)
        {
            cout << "Invalid number of layers." << endl;
            cout << "insert number of layers: ";
            continue;
        }
        
        break;
        }

        cout << " layers" << endl;
        sleep(2);

        cout << "Do you want to insert needed bake time? (1=yes/0=no): ";
        cin >> decision;
        //----------------------------------------------------------------------------------
        switch (decision)
        {
        case 1:
            while (true)
            {
                cout <<"insert time in oven: ";
                if (!(cin >> timeInOven))
            {
                cin.clear(); // Clear the error flag
                cin.ignore(10000, '\n'); // Discard invalid input
                cout << "Invalid input. Please enter a valid number for time in oven: ";
                continue;

            }
            if (timeInOven < 0)
            {
                cout << "Invalid needed bake time." << endl;
                continue;
            }
            if (timeInOven < neededBakeTime)
            {
                cout << "The required baking time is less than the time in the oven." << endl;
                continue;
            }
            
            break;
        }

        cout << " minutes" << endl;
            break;
        
        default:
            break;
        }
        //----------------------------------------------------------------------------------
        
        sleep(2);
        cout << "Remaining time after " << neededBakeTime << " minutes: " << remainingOvenTime(neededBakeTime, timeInOven) << " minutes" << endl;
        sleep(2);
        cout << "Preparation time for " << layers << " layers: " << preparationTime(layers) << " minutes" << endl;
        sleep(2);
        cout << "Elapsed time for " << layers << " layers and " << neededBakeTime << " elapsed minutes so far: " << elapsedTime(layers, timeInOven) << endl;
        sleep(2);
        cout << "0 to exit." << endl;
        cout << "------------------------------" << endl;
    }
    
    return 0;
}