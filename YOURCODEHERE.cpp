#include <iostream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <fstream>
#include <map>
#include <math.h>
#include <fcntl.h>

#include "431project.h"




/*
 * Not all configurations are inherently valid. (For example, L1 > L2). 
 * Returns 1 if valid, else 0.
 */
int validateConfiguration(std::string configuration){
    // is the configuration at least describing 18 integers/indices?
    if (isan18dimconfiguration(configuration) != 1)
        return 0;

    // if it is, lets convert it to an array of ints for use below
    int configurationDimsAsInts[18];
    int returnValue = 1;  // assume true, set 0 if otherwise
    extractConfiguration(configuration, configurationDimsAsInts); // Configuration parameters now available in array
    // Ensure configuration indices are within valid bounds
    for (int dim = 0; dim < 18; dim++){
        if (configurationDimsAsInts[dim] < 0 ||
            configurationDimsAsInts[dim] >= GLOB_dimensioncardinality[dim])
            return 0;
    }
    //Start of code :)
    // Calculate actual processor width
    int width = 1 << configurationDimsAsInts[0];

    // Calculate L1 cache block size in bytes
    int l1BlockSize = 8 * width;

    // Calculate L1 data cache parameters
    int dl1Sets = 32 << configurationDimsAsInts[6];
    int dl1Assoc = 1 << configurationDimsAsInts[7];
    int dl1Size = dl1Sets * l1BlockSize * dl1Assoc;

    // Calculate L1 instruction cache parameters
    int il1Sets = 32 << configurationDimsAsInts[8];
    int il1Assoc = 1 << configurationDimsAsInts[9];
    int il1Size = il1Sets * l1BlockSize * il1Assoc;

    // Calculate unified L2 cache parameters
    int ul2Sets = 256 << configurationDimsAsInts[10];
    int ul2BlockSize = 16 << configurationDimsAsInts[11];
    int ul2Assoc = 1 << configurationDimsAsInts[12];
    int ul2Size = ul2Sets * ul2BlockSize * ul2Assoc;
    
    // Validate DL1 cache capacity
    if (dl1Size < 8 * 1024 || dl1Size > 64 * 1024)
        return 0;

    // Validate IL1 cache capacity
    if (il1Size < 8 * 1024 || il1Size > 64 * 1024)
        return 0;

    // Validate UL2 cache capacity
    if (ul2Size < 128 * 1024 || ul2Size > 2048 * 1024)
        return 0;

    // Validate L2 block size relative to L1 block size
    if (ul2BlockSize < 2 * l1BlockSize)
        return 0;
    
    // Ensure L2 can contain both L1 caches
    if (ul2Size < dl1Size + il1Size)
        return 0;
    
        // Extract proposed L1 cache latencies
    int dl1Latency = 1 + configurationDimsAsInts[14];
    int il1Latency = 1 + configurationDimsAsInts[15];

    // Calculate required L1 cache latencies
    int requiredDl1Latency = 1 + log2(dl1Size / 8192)
                            + configurationDimsAsInts[7];

    int requiredIl1Latency = 1 + log2(il1Size / 8192)
                            + configurationDimsAsInts[9];

    // Validate L1 cache latencies
    if (dl1Latency != requiredDl1Latency)
        return 0;

    if (il1Latency != requiredIl1Latency)
        return 0;
    // Extract proposed L2 cache latency
    int ul2Latency = 5 + configurationDimsAsInts[16];

    // Calculate required L2 cache latency
    int requiredUl2Latency = 7 + log2(ul2Size / 131072)
                            + configurationDimsAsInts[12] - 2;

    // Validate L2 cache latency
    if (ul2Latency != requiredUl2Latency)
        return 0;
    return returnValue;
    
}




/*
 * Given the current best known configuration for a particular optimization, 
 * the current configuration, and using globally visible map of all previously 
 * investigated configurations, suggest a new, previously unexplored design 
 * point. You will only be allowed to investigate 1000 design points in a 
 * particular run, so choose wisely. Using the optimizeForX variables,
 * propose your next configuration provided the optimiztion strategy.
 */
std::string YourProposalFunction(
    std::string currentconfiguration,
    std::string bestED2Pconfiguration,
    std::string bestEDPconfiguration,
    std::string bestEDAPconfiguration,
    std::string bestED2APconfiguration,
    int optimizeforED2P,
    int optimizeforEDP,
    int optimizeforEDAP,
    int optimizeforED2AP
){
    /*
    * REPLACE THE BELOW CODE WITH YOUR PROPOSAL FUNCTION
    *
    * The proposal function below is extremely unintelligent and
    * will produce configurations that, while properly formatted, 
    * violate specified project constraints
    */    
  
    static int failedAttempts = 0;
    int configuration[18];

    // Select the best configuration for the current objective
    std::string bestConfiguration = currentconfiguration;

    if (optimizeforED2P)
        bestConfiguration = bestED2Pconfiguration;

    else if (optimizeforEDP)
        bestConfiguration = bestEDPconfiguration;

    else if (optimizeforEDAP)
        bestConfiguration = bestEDAPconfiguration;

    else if (optimizeforED2AP)
        bestConfiguration = bestED2APconfiguration;

    // Convert the best configuration into an array
    extractConfiguration(bestConfiguration, configuration);

    // Determine which refinement strategy to use
    bool performanceOriented = optimizeforED2P || optimizeforED2AP;

    // Parameters that can be independently modified
    int modifiableParams[15] = {
        0, 1, 2, 3, 4, 5, 6, 7,
        8, 9, 10, 11, 12, 13, 17
    };

    // Randomly select a parameter to modify
    int selectedParam = modifiableParams[rand() % 15];

    // Determine direction of modification
    int direction;

    if (performanceOriented){
        if (rand() % 100 < 70)
            direction = 1;
        else
            direction = -1;
    }
    else{
        if (rand() % 100 < 70)
            direction = -1;
        else
            direction = 1;
    }

    // Reverse direction if modification exceeds bounds
    if (configuration[selectedParam] + direction < 0 ||
        configuration[selectedParam] + direction >=
        GLOB_dimensioncardinality[selectedParam]){

        direction = -direction;
    }

    // Modify selected parameter
    // Branch predictors are handled separately
    if (selectedParam == 17){
        int oldValue = configuration[17];

        do{
            configuration[17] =
                rand() % GLOB_dimensioncardinality[17];
        } while (configuration[17] == oldValue);
    }
    else{
        configuration[selectedParam] += direction;
    }

    // Explore a new configuration if local search gets stuck
    if (failedAttempts >= 30){
        for (int dim = 0; dim < 18; dim++){
            configuration[dim] =
                rand() % GLOB_dimensioncardinality[dim];
        }
    }

    // Recalculate processor width and L1 block size
    int width = 1 << configuration[0];
    int l1BlockSize = 8 * width;

    // Recalculate DL1 capacity
    int dl1Sets = 32 << configuration[6];
    int dl1Assoc = 1 << configuration[7];
    int dl1Size = dl1Sets * l1BlockSize * dl1Assoc;

    // Recalculate IL1 capacity
    int il1Sets = 32 << configuration[8];
    int il1Assoc = 1 << configuration[9];
    int il1Size = il1Sets * l1BlockSize * il1Assoc;

    // Recalculate UL2 capacity
    int ul2Sets = 256 << configuration[10];
    int ul2BlockSize = 16 << configuration[11];
    int ul2Assoc = 1 << configuration[12];
    int ul2Size = ul2Sets * ul2BlockSize * ul2Assoc;

    // Reject invalid capacities before calculating latencies
    if (dl1Size < 8 * 1024 || dl1Size > 64 * 1024 ||
        il1Size < 8 * 1024 || il1Size > 64 * 1024 ||
        ul2Size < 128 * 1024 || ul2Size > 2048 * 1024){

        failedAttempts++;
        return currentconfiguration;
    }

    // Update DL1 latency index
    configuration[14] = log2(dl1Size / 8192.0)
                        + configuration[7];

    // Update IL1 latency index
    configuration[15] = log2(il1Size / 8192.0)
                        + configuration[9];

    // Update UL2 latency index
    configuration[16] = log2(ul2Size / 131072.0)
                        + configuration[12];

    // Convert modified array into a configuration string
    std::string proposedConfiguration =
        compactConfiguration(configuration);

    // Check if configuration is valid and has not been evaluated
    if (validateConfiguration(proposedConfiguration) == 1 &&
        GLOB_seen_configurations[proposedConfiguration] == 0){

        failedAttempts = 0;
        return proposedConfiguration;
    }

    // Record unsuccessful proposal attempt
    failedAttempts++;

    return currentconfiguration;
}

