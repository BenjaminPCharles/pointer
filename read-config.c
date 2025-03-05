#include <stdio.h>
#include <stdlib.h>

char user_name[100];
int config_hour_by_week;
int config_day_by_week;
int config_start_hour;

/*
* Calculates how many minutes user should work by day
*/
int calculates_hour_of_work(int config_hour_by_week, int config_day_by_week) {
    int hour_by_day = config_hour_by_week / config_day_by_week;

    int hour_of_work_by_day_in_min = hour_by_day * 60 + (config_hour_by_week % config_day_by_week) * 60 / config_day_by_week;

    return hour_of_work_by_day_in_min;
}

/**
* Use to read the value from file
*/
void read_config() 
{
    FILE *file = fopen("config.txt", "r");
    if (file != NULL) 
    {
        fscanf(file, "%s", user_name); 

        fscanf(file, "%d", &config_hour_by_week); 

        fscanf(file, "%d", &config_day_by_week); 

        fscanf(file, "%d", &config_start_hour); 

        fclose(file); 
    } else 
    {
        printf("ERROR : Unable to open the file config.txt please read the README.md and follow the step.\n");
    }
}