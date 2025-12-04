#include <stdio.h>

void calculatefuel(int fuel, int consumption, int recharge, int solarbonus, int planet, int totalplanets) {
  
    if (fuel <= 0) {
        printf("Fuel exhausted! Mission failed.\n");
        return;
    }
    if (planet > totalplanets) {
        printf("Journey completed successfully!\n");
        return;
    }
 
    fuel -= consumption;


    fuel += recharge;

 
    if (planet % 4 == 0) {
        fuel += solarbonus;
    }

    if (fuel < 0) fuel = 0;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

  
    calculatefuel(fuel, consumption, recharge, solarbonus, planet + 1, totalplanets);
}

int main() {
    int fuel = 500;
    int consumption = 60;
    int recharge = 20;
    int solarbonus = 100;
    int totalplanets = 10;

    calculatefuel(fuel, consumption, recharge, solarbonus, 1, totalplanets);

    return 0;
}

