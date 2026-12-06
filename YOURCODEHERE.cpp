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
  
    // produces an essentially random proposal
    int configuration[18];
    for(int dim = 0; dim < 18; dim++){
        configuration[dim] = rand() % GLOB_dimensioncardinality[dim];
    }

    return compactConfiguration(configuration);
}

