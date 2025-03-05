#include <stdio.h>

// Global variable 
int note_file_text = 0;
int hour_by_day_file_text = 0;

// Use to read the value from file
void read_note() 
{
    FILE *file = fopen("average.txt", "r");
    if (file != NULL) 
    {
        // Read first value
        fscanf(file, "%d", &note_file_text);

         // Read second value
        int secondValue;
        fscanf(file, "%d", &hour_by_day_file_text);

        // Close file
        fclose(file);
    }
}

// Use to save new value or replace old value into file
void save_note(int note, int minutes) 
{
    read_note(); 
    int average = note + note_file_text;
    int total_min_in_hours = minutes + hour_by_day_file_text;

    if(note == 0 && minutes == 0)
    {
        average = 0;
        total_min_in_hours = 0;
    }

    FILE *file = fopen("average.txt", "w");

    if (file != NULL) 
    {
        fprintf(file, "%d %d", average, total_min_in_hours);
        fclose(file);
    } else 
    {
        printf("ERROR : Unable to open the file.\n");
    }
}

// Use to display value
void display_note() 
{
    printf("Current value %d %d\n", note_file_text, hour_by_day_file_text);
}
