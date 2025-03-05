#include <stdbool.h> //bool
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h> //signal
#include <unistd.h> //sleep

// Other part of my prog
#include "note-management.c"
#include "editor.c"
#include "manage-os.c"
#include "read-config.c"

// Global values
#define GARDE_SIZE 10
int garde[GARDE_SIZE];
int sentence_index = 0;
int previous_hour = 0;
int previous_min = 0;
int minutes = 0;
int minutes_since_started = 0; // DEBUG should be 0 <========================================================================================================================
int break_time = 1;
bool is_daily_review_updated = false;
bool is_garde_recorded = false;
int hour_before_record = 0;
int how_many_min_user_should_work = 0;
int starting_day = 0;

// Time struct
struct TimeInfo
{
    int day_of_week;
    int day_of_month;
    int month;
    int year;
    int hour;
    int min;
    int sec;
};

// Initial function
struct TimeInfo update_time_info(void);
void check_time(struct TimeInfo time);
void record_grade();
int array_length(int array[]);
void compute_garde_day(int garde[], int length, struct TimeInfo time, int min_by_day);
bool each_hour(int hour);
bool each_min(int min);
void handle_interrupt(int sig);
void compute_garde_week(struct TimeInfo time);
int get_previous_monday(int friday, int month, int year);
float convert_minutes_to_hours(int minutes);


int main(void)
{
    signal(SIGINT, handle_interrupt);

   
    read_config();
    how_many_min_user_should_work += calculates_hour_of_work(config_hour_by_week, config_day_by_week);
    starting_day += config_start_hour + 1;

    printf("Hi! %s, ", user_name);
    printf("the program is running. To stop it, use Ctrl+C.\n"); // Tell user how to stop the program

    while (1) // Infinite loop, this program is running indefinitely
    {
        struct TimeInfo time = update_time_info();
        check_time(time);
        sleep(1); 
    }

    return 0;
}

/*
* Update time data
*/
struct TimeInfo update_time_info(void)
{
    struct TimeInfo time_info; // Create new instance of struct

    // Get current hour
    time_t actual_time;
    struct tm *info_time;

    time(&actual_time);
    info_time = localtime(&actual_time);

    // Save values into struct
    time_info.day_of_week = info_time->tm_wday;
    time_info.day_of_month = info_time->tm_mday;
    time_info.month = info_time->tm_mon + 1;
    time_info.year = info_time->tm_year + 1900;
    time_info.hour = info_time->tm_hour;
    time_info.min = info_time->tm_min;
    time_info.sec = info_time->tm_sec;

    if(each_min(time_info.min))
    {
        minutes_since_started++;
    }

    printf("%02d:%02d:%02d => %i \r", time_info.hour,time_info.min,time_info.sec, minutes_since_started);

    fflush(stdout);

    // Return struct
    return time_info;
}


/*
* Use to display data at certain times
*/
void check_time(struct TimeInfo time)
{

    if(previous_hour == 0 && hour_before_record == 0){
        previous_hour = time.hour;
        hour_before_record = time.hour;
    }

   if (is_garde_recorded)
    {
    printf("Initial values:\n");
    printf("is_garde_recorded: %d\n", is_garde_recorded);
    printf("time.hour: %d\n", time.hour);
    printf("hour_before_record: %d\n", hour_before_record);
    printf("minutes_since_started: %d\n", minutes_since_started);

        int elapsed_minutes;
        if (hour_before_record + 1 < time.hour)
        {
            printf("HOURS !!:\n");
            elapsed_minutes = 60; 
        }
        else
        {
            printf("MIN !!:\n");
            elapsed_minutes = time.min; 
        }
        minutes_since_started += elapsed_minutes;
        hour_before_record += 1;
        is_garde_recorded = false;
    }

    if (minutes_since_started >= how_many_min_user_should_work && !is_daily_review_updated)
    {
        display_notification_by_os("Your day is over!"); 
        is_daily_review_updated = true;
    }

    if ((each_hour(time.hour) ) && (time.hour >= starting_day && time.hour <= 18))
    {
        is_garde_recorded = true;
        record_grade();
    }
}

/*
* Ask how user felt about day and save his answer
*/
void record_grade()
{
    srand(time(NULL)); // Prevents getting the same number multiple times.
    display_notification_by_os("An hour has gone by and it is time to take stock of the situation."); // Display notification

    int how_many_sentences_sent = 0;
    int sentences_dictionary_index = 0;
    int note_garde = 0;
     printf("minutes_since_started: %d\n", minutes_since_started);
    char sentences[5][150] = {
        "Do you feel well currently?",
        "Do you find the code you've written in the last hour satisfactory?",
        "Are you satisfied with how you've managed the current task?",
        "Do you think your skills have been well utilized in the work you've recently completed?",
        "Have you encountered any specific difficulties in your work over the last hour?", 
        };


        char break_response;
        int break_time;
        printf("\n");
        printf("Have you worked last hour? (y, n) ");
        scanf(" %c", &break_response); 

        while (break_response != 'y' && break_response != 'n') 
        {
            printf("Invalid input. Please enter 'y' or 'n'. Please try again.\n");
            scanf(" %c", &break_response);
        }

        if (break_response == 'n') 
        {
            printf("Questions will be skipped.\n");
            printf("How many minutes of break have you taken?\n");
           while (scanf("%i", &break_time) != 1 || break_time < 0 || break_time > 120)
           {
                printf("Invalid input. Please enter a number between 0 and 120. Please try again.\n");
                while (getchar() != '\n'); // Clear the input buffer in case of non-integer input
            }
                minutes_since_started -= break_time;
                garde[sentence_index] = 0;
                sentence_index++;

            return; // Exit the function
        }

    do {
        char response;
       
        printf("%s (y, n) ", sentences[sentences_dictionary_index]);
        scanf(" %c", &response); 
      
        while (response != 'y' && response != 'n' && response != 's') 
        { 
            printf("Invalid input. Please enter 'y' or 'n'. Please try again.\n");
            scanf(" %c", &response);
        }

        if(response == 'y' && sentences_dictionary_index == 4 )
        {
            sentences_dictionary_index++;
            printf("Do you think that this is an insurmountable problem? (y, n) ");
            scanf(" %c", &response); 
            while (response != 'y' && response != 'n' && response != 's') 
             { 
                printf("Invalid input. Please enter 'y' or 'n'. Please try again.\n");
                scanf(" %c", &response);
            }
            if(response == 'n')
            {
                note_garde++;
            }
        }

        if (response == 'y' && sentences_dictionary_index < 4 || response == 'n' && sentences_dictionary_index == 4) 
        {
            note_garde++; 
        }

        how_many_sentences_sent++;
        sentences_dictionary_index++;

        if(how_many_sentences_sent == 5)
        {
            int note_garde_average = note_garde * 2;
            garde[sentence_index] = (note_garde_average == 0) ? 1 : note_garde_average; 
        }

    }  while ((garde[sentence_index] < 1 || garde[sentence_index] > 10) && how_many_sentences_sent < 5);

    sentence_index++;
}

/*
* Average of fell about day and return sentence
*/
void compute_garde_day(int score[], int length, struct TimeInfo time, int min_by_day)
{
    int compute_score = 0;
    for (int i = 0; i < length; i++)
    {
        compute_score += score[i];
    }

    int average = 0;
    if(compute_score != 0){
        average = compute_score / length;
        average = (average * 2);
    }

    float total_hours = convert_minutes_to_hours(min_by_day);

    if (average >= 1 && average < 5)
    {
        edit_daily_review("## Le %02d/%02d/%04d\n<br>**Note de la journée:** %d/20\n<br>Today is really a lousy day, nothing seems to be working as planned.\n<br>**Nombre d'heurs:** %.2fh\n<br>", time.day_of_month, time.month, time.year, average, total_hours);
        printf("Today is really a lousy day, nothing seems to be working as planned. %d/20\n", average);
        save_note(average, min_by_day);
    }
    else if (average >= 5 && average < 10)
    {
        edit_daily_review("## Le %02d/%02d/%04d\n<br>**Note de la journée:** %d/20\n<br>The day is not great, a few unexpected events make things a bit complicated\n<br>**Nombre d'heurs:** %.2fh\n<br>", time.day_of_month, time.month, time.year, average,  total_hours);
        printf("The day is not great, a few unexpected events make things a bit complicated. %d/20\n", average);
        save_note(average, min_by_day);
    }
    else if (average == 10)
    {
        edit_daily_review("## Le %02d/%02d/%04d\n<br>**Note de la journée:** %d/20\n<br>It's an average day, nothing spectacular or disappointing.\n<br>**Nombre d'heurs:** %.2fh\n<br>", time.day_of_month, time.month, time.year, average,  total_hours);
        printf("It's an average day, nothing spectacular or disappointing. %d/20\n", average);
        save_note(average, min_by_day);
    }
    else if (average > 10 && average < 15)
    {
        edit_daily_review("## Le %02d/%02d/%04d\n<br>**Note de la journée:** %d/20\n<br>You're above average today, things seem to be going well.\n<br>**Nombre d'heurs:** %.2fh\n<br>", time.day_of_month, time.month, time.year, average,  total_hours);
        printf("You're above average today, things seem to be going well. %d/20\n", average);
        save_note(average, min_by_day);
    }
    else if (average >= 15 && average <= 19)
    {
        edit_daily_review("## Le %02d/%02d/%04d\n<br>**Note de la journée:** %d/20\n<br>You're doing great today, everything seems to be going as expected.\n<br>**Nombre d'heurs:** %.2fh\n<br>", time.day_of_month, time.month, time.year, average,  total_hours);
        printf("You're doing great today, everything seems to be going as expected. %d/20\n", average);
        save_note(average, min_by_day);
    }
    else if (average == 20)
    {
        edit_daily_review("## Le %02d/%02d/%04d\n<br>**Note de la journée:** %d/20\n<br>The day is perfect, everything is going smoothly.\n<br>**Nombre d'heurs:** %.2fh\n<br>", time.day_of_month, time.month, time.year, average,  total_hours);
        printf("The day is perfect, everything is going smoothly. %d/20\n", average);
        save_note(average, min_by_day);
    }
}

/*
* Average of fell about day and return sentence 
*/
void compute_garde_week(struct TimeInfo time)
{
    read_note(); // Read values from file

    int note_of_each_days = note_file_text;
    int min_of_each_day = hour_by_day_file_text;

    int average = note_of_each_days / 5;

    float total_hours = convert_minutes_to_hours(min_of_each_day);

    int starting_day_of_week = get_previous_monday(time.day_of_month, time.month, time.year);

    edit_daily_review("# Semaine du %02d au %02d/%02d\n<br>**Note de la semaine:** %d/20\n<br>**Nombre d'heurs:** %.2fh\n<br>", starting_day_of_week, time.day_of_month, time.month, average, total_hours);
    save_note(0, 0); 
}

/**
* Determine date of previous monday by current friday
*/
int get_previous_monday(int friday, int month, int year) {
    int daysInNormalMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int daysInLeapMonth[12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Determining if the current year is a leap year
    int leapYear = 0;
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) 
    {
        leapYear = 1;
    }
    
    // Determining the number of days in the given month
    int daysInMonth = (leapYear) ? daysInLeapMonth[month - 1] : daysInNormalMonth[month - 1];
    
    // Calculating the previous Monday
    int daysSinceFriday = 7 - friday; // Days from Friday to Sunday
    int daysToMonday = 3 - daysSinceFriday; // Days from Sunday to Monday
    int previousMonday = daysToMonday;

    // Adjusting for previous month
    if (previousMonday < 0) 
    {
        month--; // Move to previous month
        if (month == 0) 
        {
            month = 12; 
            year--; // Move to previous year
            leapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        }
        daysInMonth = (leapYear) ? daysInLeapMonth[month - 1] : daysInNormalMonth[month - 1];
        previousMonday += daysInMonth; // Add days of previous month
    }
    
    return previousMonday;
}

/*
 * Function to execute when interrupted (Ctrl+C)
*/
void handle_interrupt(int sig) 
{
    printf("\nThank's have good day!\n");

    // Get current time
    struct TimeInfo current_time = update_time_info();

   
    int length = array_length(garde);

    compute_garde_day(garde, length, current_time, minutes_since_started); // core dumped 


    if(current_time.day_of_week == 5)
    {
        compute_garde_week(current_time);
    }

    exit(0);

}

/*
* Compute length of int array
*/
int array_length(int array[])
{
    int i = 0;
    while (array[i] != 0)
    {
        i++;
    }
    return i;
}

/*
* Return true if hour change
*/
bool each_hour(int hour)
{
    int current_hour = hour;

    if (current_hour != previous_hour)
    {
        previous_hour ++;
        return true;
    }
    return false;
}

/*
* Return true if min change
*/
bool each_min(int min)
{
    int current_min = min;
    if (current_min != previous_min)
    {
        previous_min = current_min;
        return true;
    }
    return false;
}

/*
* Convert minutes to hours
*/
float convert_minutes_to_hours(int minutes) {
    int hours = minutes / 60;
    int remaining_minutes = minutes % 60;
    float hours_float = hours + (float)remaining_minutes / 100.0f;
    return hours_float;
}
