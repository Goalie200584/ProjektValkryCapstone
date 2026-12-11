#include "../config.h"
namespace simulation{
    //void simulate_crash(); // uses random() to generate a random array of fully loaded simulated crash data ; implemented later, maybe never 
    //void use_simulated_data(); // preloads data into both the history and after crash data from a previousaly generated random crash simulation
    void simulateLockint16_t(bool lock, int16_t data, int sensor_and_timeline, int sim_index);
    void simulateLockuint32_t(bool lock, uint32_t data, int sensor, int sensor_and_timeline, int sim_index);
    void setupSimulation();
}