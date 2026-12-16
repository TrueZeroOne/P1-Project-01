#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

#include "defines.h"
#include "preventativeMeasures.h"

/**
 *
 */

/**
 * Reduces the transmission rate (beta) based on how effective handwashing is at preventing the spread of infection.
 * @param beta Transmission rate, between 0 and 1
 * @param effectiveness Effectiveness of heightened handwashing, between 0 and 1
 * @return
 */
double applyHandwashing(settings settings) {
    return settings.beta * (1.0 - settings.handwashingEffectiveness);
}

/**
 * Reduces the transmission rate (beta) based on the effectiveness of masks in preventing the transmission of infection.
 * @param beta Transmission rate, between 0 and 1
 * @param effectiveness Effectiveness of using masks, between 0 and 1
 * @return
 */
double applyMasks(settings settings) {
    return settings.beta * (1.0 - settings.maskEffectiveness);
}

/**
 * Vaccinates individuals in the population based on the given vaccination rate.
 * Each unvaccinated individual has an independent probability of being vaccinated.
 * @param population Array of all people
 * @param amountOfPeople Number of people in the array
 * @param vaccinationRate Chance of people being vaccinated, between 0 and 1
 */
void vaccinatePopulation(person* population, settings settings) {

    // Check that the vaccination rate is within the valid range.
    assert(settings.vaccinationRate >= 0.0 && settings.vaccinationRate <= 1.0);

    // Loop through every individual in the population.
    for (int i = 0; i < settings.amountOfPeople; i++) {

        // Vaccinate individuals
        if (randomUniform() < settings.vaccinationRate) {
            population[i].vaccinated = 1;
        }
    }
}
