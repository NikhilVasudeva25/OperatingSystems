/**
    @file replace.c
    @author Nikhil Vasudeva (nvasude4)
    This class is reponsible for the functionality of the madlib
    class by replacing placeholders in a madlib text
*/

#include "replace.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

/**
    Replaces a placeholder text in "line" with the given input word. Depending 
    on the size of the word parameter, the size of the line array should adjust
    accordingly
    @param line A madlib line of text that contains the placeholder
    @param word The word that will be used to replace the placeholder
    @param placeholder The text that will be replaced by the word array
*/
void replaceWord(char line[LINE_MAX + 1], char word[FIELD_MAX + 1], char placeholder[]) 
{
    // Represents the length of the line array parameter
    int linelen = strlen(line);
    // The length of the placeholder array parameter
    int placeholderlen = strlen(placeholder);
    // A temporary version of the line parameter as it is being adjusted
    char tempLine[LINE_MAX + 1];
    // Temporary length variable
    int length = 0;
    for(int i = 0; i < linelen; i++) {
        // Matches if placeholder is found in the line
        if(strncmp(placeholder, &line[i], placeholderlen) == 0) {
            //Length of the word array parameter
            int wordlen = strlen(word);
            for(int n = 0; n < wordlen; n++) {
                tempLine[length] = word[n];
                length++;
            }
            //Updates i after placeholer has been replaced
            i = i + (placeholderlen - 1);
        }
        else {
            tempLine[length] = line[i];
            length++;
        }
    }
    // Puts null terminator at newly adjusted line
    tempLine[length] = '\0';
    //Copys the temporary adjust line into the original line array
    strcpy(line, tempLine);
}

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
bool computeLen(char line[LINE_MAX + 1], char word[FIELD_MAX + 1], char placeholder[]) 
{
    // The length of the line array parameter
    int lengthline = strlen(line);
    // The length of the word array parameter
    int lengthword = strlen(word);
    // The length of the placeholder array parameter
    int lengthplaceholder = strlen(placeholder);
    // Calculates the difference that line will have after replacing placeholder with word
    int replacelength = lengthword - lengthplaceholder;
    if(lengthline + replacelength > LINE_MAX) {
        return false;
    }
    return true;
}

