// Jack Larson
// 10/23/25
// Given a temperature and a scale to convert to and from, output the converted temperature, category, and advisory.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // declare temperature int
    double temperature;

    // prompt user for input for temperature
    printf("Enter the temperature value: ");
    // initialize string buffer
    char buffer[16];
    // get string from user
    fgets(buffer, 16, stdin);

    // check if the newline was in this scan
    if (strchr(buffer, '\n') == NULL)
    {
        // clear extra characters past 16
        while (getchar() != '\n')
            continue;
    }

    // declare end-of-double pointer
    char *end;
    // convert from string to double
    temperature = strtod(buffer, &end);
    // catch failures to convert
    while (end == &(buffer[0]))
    {
        // warn user about invalid temperature
        printf("Invalid temperature (Temperature must be a number)\n");
        // repeat prompt
        printf("Enter the temperature value: ");
        // get string from user
        fgets(buffer, 16, stdin);

        // check if the newline was in this scan
        if (strchr(buffer, '\n') == NULL)
        {
            // clear extra characters past 16
            while (getchar() != '\n')
                continue;
        }

        // reconvert value
        temperature = strtod(buffer, &end);
    }

    // initialize original and convert with dummy values
    char original = 'a';
    char convert = 'a';

    // until the input is valid
    while (!strchr("CFK", original))
    {
        // request a scale
        printf("Enter the original scale (C, F, or K): ");
        // get input
        original = getchar();
        // if there are any characters
        if (original != '\n')
        {
            // clear extra characters
            while (getchar() != '\n')
                continue;
        }
        // if the input is invalid
        if (!strchr("CFK", original))
        {
            // warn the user
            printf("Invalid scale (Scale must be C, F, or K)\n");
        }
    }
    // until the input is valid
    while (!strchr("CFK", convert))
    {
        // request a scale
        printf("Enter the scale to convert to (C, F, or K): ");
        // get input
        convert = getchar();
        // if there are any characters
        if (convert != '\n')
        {
            // clear extra characters
            while (getchar() != '\n')
                continue;
        }
        // if the input is invalid
        if (!strchr("CFK", convert))
        {
            // warn the user
            printf("Invalid scale (Scale must be C, F, or K)\n");
        }
    }
    // declare celsius value
    double celsius;
    // switch by original scale
    switch (original)
    {
    case 'C':
        // convert from C to C
        celsius = temperature;
        break;
    case 'F':
        // convert from F to C
        celsius = (temperature - 32) * 5 / 9;
        break;
    case 'K':
        // convert from K to C
        celsius = temperature - 273.15;
    }
    // declare converted value
    double converted;
    // switch by convert scale
    switch (convert)
    {
    case 'C':
        // convert from C to C
        converted = celsius;
        break;
    case 'F':
        // convert from C to F
        converted = celsius * 9 / 5 + 32;
        break;
    case 'K':
        // convert from C to K
        converted = celsius + 273.15;
    }

    // print the converted temperature to two decimal places as well as the convert scale
    printf("Converted temperature: %.2f %c\n", converted, convert);

    // if below freezing
    if (celsius < 0)
    {
        // print freeze warning
        printf("Temperature category: Freezing\nWeather advisory: Watch for ice!");
    }
    // if below cold value
    else if (celsius < 10)
    {
        // print cold warning
        printf("Temperature category: Cold\nWeather advisory: Wear a jacket!");
    }
    // if below hot value
    else if (celsius < 25)
    {
        // print comfortable warning
        printf("Temperature category: Comfortable\nWeather advisory: Go outside!");
    }
    // if above hot value
    else if (celsius < 35)
    {
        // print hot warning
        printf("Temperature category: Hot\nWeather advisory: Drink lots of water!");
    }
    // if above extreme heat value
    else
    {
        // print extreme heat warning
        printf("Temperature category: Extreme Heat\nWeather advisory: Stay indoors!");
    }

    // return
    return 0;
}