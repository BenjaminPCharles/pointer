#include <stdio.h>
#include <stdlib.h>

// Use to edit daily-review file
void edit_daily_review(const char *line, int day, int month, int year ,int average, float min) 
{
    // Read file
    FILE *existing_file = fopen("daily-review.md", "r");

     // If file does not exist, create it
    if (existing_file == NULL) {

        existing_file = fopen("daily-review.md", "w");

        if (existing_file == NULL) {
            perror("Unable to create file");
            return;
        }

        fclose(existing_file); // Close the file after creation
        existing_file = fopen("daily-review.md", "r"); // Reopen for reading
    }

    // File already exists
    if (existing_file != NULL) {

        // Move the file cursor to the end of the file to determine its size
        fseek(existing_file, 0, SEEK_END);
        long file_size = ftell(existing_file);
        fseek(existing_file, 0, SEEK_SET);

        // Allocate memory to store the existing data
        // Read the data from the file into the allocated memory
        char *existing_data = (char *)malloc(file_size + 1);
        fread(existing_data, 1, file_size, existing_file);
        fclose(existing_file);

        // Null-terminate the data to ensure proper string handling
        existing_data[file_size] = '\0';

        // Open file in write mode
        FILE *file = fopen("daily-review.md", "w");

        if (file != NULL) 
        {
            // Write the new line at the beginning
            fprintf(file, line, day, month, year, average, min);

            // Add a newline to create a blank line in the file
            fprintf(file, "\n");

            // Write the existing data after the new line
            fprintf(file, "%s", existing_data);
            fclose(file);
        } else 
        {
            perror("File canno't be open");
        }

        free(existing_data);
    }
}
