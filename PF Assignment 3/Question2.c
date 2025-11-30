#include <stdio.h>

void printStatus(int planet, int fuel) {
    if (fuel < 0) fuel = 0;
    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
}

void calculateFuel(int fuel, int consumption, int solarBonus,
                   int rechargeAtPlanet[], int planet, int totalPlanets) {

    if (planet > totalPlanets) {
        printf("Mission completed successfully.\n");
        return;
    }

    fuel -= consumption;

    if (rechargeAtPlanet != NULL) {
        fuel += rechargeAtPlanet[planet];
    }

    if (planet % 4 == 0) {
        fuel += solarBonus;
    }

    printStatus(planet, fuel);

    if (fuel <= 0) {
        printf("Fuel exhausted at planet %d. Mission failed.\n", planet);
        return;
    }

    calculateFuel(fuel, consumption, solarBonus, rechargeAtPlanet, planet + 1, totalPlanets);
}

int main() {
    int totalPlanets = 7;
    int initialFuel = 100;
    int consumption = 15;
    int solarBonus = 20;

    int rechargeAtPlanet[8] = {0};
    rechargeAtPlanet[2] = 10;
    rechargeAtPlanet[5] = 5;
    
    calculateFuel(initialFuel, consumption, solarBonus, rechargeAtPlanet, 1, totalPlanets);

    return 0;
}
