/**
    @file replace.h
    @author Nikhil Vasudeva (nvasude4)
    This file represents the header file for the replace.c
 */

#include <stdbool.h>

/** Maximum length for replacement string. */
#define FIELD_MAX 24

/** Maximum length for line of text. */
#define LINE_MAX 100

/**
    Replaces a placeholder text in "line" with the given input word. Depending 
    on the size of the word parameter, the size of the line array should adjust
    accordingly
    @param line A madlib line of text that contains the placeholder
    @param word The word that will be used to replace the placeholder
    @param placeholder The text that will be replaced by the word array
*/
void replaceWord(char line[LINE_MAX + 1], char word[FIELD_MAX + 1], char placeholder[]);

/**
    Computes the new length of the line array after 
    replacing the placeholder with the given word. This
    function is used as a checker in the main method to make
    sure that the madlib line will never exceed the LINE_MAX 
    character limit
    @param line The text line that is being checked for exceeding a limit
    @param word The word that will replace the placeholder in the madlib line
    @param placeholder The text-word that is being replaced by word
    @return boolean value dictating whether the line exceeded the character limit after replacement
*/
bool computeLen(char line[LINE_MAX + 1], char word[FIELD_MAX + 1], char placeholder[]);