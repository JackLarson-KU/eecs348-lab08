// Jack Larson
// 10/23/25
// Given a total score, output all possible combinations of scoring plays to achieve it.

// https://man7.org/linux/man-pages/man3/strtol.3.html used to replace scanf to be able to detect errors in input.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // declare score int
    int score;

    // loop until broken
    while (1)
    {
        // prompt user for input for score
        printf("Enter the NFL score (Enter 1 to stop): ");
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

        // declare end-of-int pointer
        char *end;
        // convert from string to int
        score = strtol(buffer, &end, 10);
        // catch failures to convert
        if (end == &(buffer[0]))
        {
            // warn user about invalid score
            printf("Invalid score (Score must be an integer)\n");
            // skip this iteration and prompt again
            continue;
        }
        // catch negative scores
        if (score < 0)
        {
            // warn user about invalid score
            printf("Invalid score (Score cannot be negative)\n");
            // skip this iteration and prompt again
            continue;
        }
        // catch exit condition
        if (score == 1)
        {
            // break from loop manually
            break;
        }

        // write description of output
        printf("Possible combinations of scoring plays if a team’s score is %d:\n", score);

        // loop through possible number of conversions
        for (int conversions = 0; conversions * 8 <= score; conversions++)
        {
            // store the leftover points for this number of conversions
            int scoreAfterConversions = score - conversions * 8;

            // loop through possible number of extra points
            for (int extraPoints = 0; extraPoints * 7 <= scoreAfterConversions; extraPoints++)
            {
                // store the leftover points for this number of extra points
                int scoreAfterExtraPoints = scoreAfterConversions - extraPoints * 7;

                // loop through possible number of touchdowns
                for (int touchDowns = 0; touchDowns * 6 <= scoreAfterExtraPoints; touchDowns++)
                {
                    // store the leftover points for this number of touchdowns
                    int scoreAfterTouchDowns = scoreAfterExtraPoints - touchDowns * 6;

                    // loop through possible number of field goals
                    for (int fieldGoals = 0; fieldGoals * 3 <= scoreAfterTouchDowns; fieldGoals++)
                    {
                        // store the leftover points for this number of field goals
                        int scoreAfterFieldGoals = scoreAfterTouchDowns - fieldGoals * 3;

                        // if the leftover points can be accounted for by safeties
                        if (scoreAfterFieldGoals % 2 == 0)
                        {
                            // the score is valid and is writted to the output
                            printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n", conversions, extraPoints, touchDowns, fieldGoals, scoreAfterFieldGoals / 2);
                        }
                    }
                }
            }
        }
    }

    // return
    return 0;
}