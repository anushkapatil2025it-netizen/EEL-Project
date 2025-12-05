#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define EARTH_RADIUS 6371.0  // in km

/* Function to calculate distance using Haversine formula */
float distanceKM(float lat1, float lon1, float lat2, float lon2)
{
    float dlat = (lat2 - lat1) * M_PI / 180.0;
    float dlon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    float a = sin(dlat/2)*sin(dlat/2) +
              sin(dlon/2)*sin(dlon/2)*cos(lat1)*cos(lat2);

    float c = 2 * atan2(sqrt(a), sqrt(1-a));

    return EARTH_RADIUS * c;   // returns distance in km
}

/* GPS Parsing */
void parseGPS(char gpsData[], float *lat, float *lon)
{
    int commaCount = 0, i = 0;
    char latStr[20], lonStr[20];
    int li = 0, lo = 0;

    while (gpsData[i] != '\0')
    {
        if (gpsData[i] == ',')
            commaCount++;

        else if (commaCount == 1)
            latStr[li++] = gpsData[i];

        else if (commaCount == 2)
            lonStr[lo++] = gpsData[i];

        i++;
    }

    latStr[li] = '\0';
    lonStr[lo] = '\0';

    *lat = atof(latStr);
    *lon = atof(lonStr);
}

int main()
{
    char gpsData[50];
    float lat, lon, prevLat = 0, prevLon = 0;
    float totalDistance = 0, dist = 0;

    FILE *fp = fopen("tracking_log.txt", "w");

    printf("\n================================================\n");
    printf("     ADVANCED REAL-TIME LOCATION TRACKING\n");
    printf("================================================\n");

    for (int i = 1; i <= 5; i++)
    {
        printf("\nEnter GPS data like:  $GPS,18.5204,73.8567\n");
        printf("GPS Input %d: ", i);
        scanf("%s", gpsData);

        /* Validate input */
        if (strncmp(gpsData, "$GPS", 4) != 0)
        {
            printf("Invalid Format! Must start with $GPS.\n");
            i--;
            continue;
        }

        parseGPS(gpsData, &lat, &lon);

        printf("\n--- LIVE UPDATE %d ---\n", i);
        printf("Latitude      : %.6f\n", lat);
        printf("Longitude     : %.6f\n", lon);

        if (i > 1)
        {
            dist = distanceKM(prevLat, prevLon, lat, lon);
            totalDistance += dist;

            printf("Distance Moved: %.4f km\n", dist);
            printf("Speed         : %.4f km/s (simulated)\n", dist);
        }
        else
        {
            printf("Starting Point Set.\n");
        }

        fprintf(fp, "%d. Lat: %.6f  Lon: %.6f  Dist: %.4f km\n",
                i, lat, lon, dist);

        prevLat = lat;
        prevLon = lon;

        sleep(1);
    }

    fclose(fp);

    printf("\n================================================\n");
    printf(" Tracking Finished.\n");
    printf(" Total Distance Travelled: %.4f km\n", totalDistance);
    printf(" Log File Saved: tracking_log.txt\n");
    printf("================================================\n");

    return 0;
}
