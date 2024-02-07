/**
    @file madlib.c
    @author Nikhil Vasudeva (nvsaude4)
    This class represents a madlib. A madlib is where a user
    inputs two nouns, a verb, an adjective, and an adverb
    as replacement words to create a humorous story
*/
#include "input.h"
#include "replace.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
/**
    This method contains the functionality of the entire program. It calls
    methods from replace.c and input.c to read in user input and use it
    as replacement for placeholders in a given madlib
    @return program exit status
*/
int main() 
{
    // The first noun that will be used for replacement in the madlib
    char noun1[FIELD_MAX + 1] = "";
    readWord(noun1);
    // The second noun that will be used for replacement in the madlib
    char noun2[FIELD_MAX + 1] = "";
    readWord(noun2);
    // The verb that will be used for replacement in the madlib
    char verb[FIELD_MAX + 1] = "";
    readWord(verb);
    // The adjective that will be used for replacement in the madlib
    char adjective[FIELD_MAX + 1] = "";
    readWord(adjective);
    // The adverb that will be used for replacement in the madlib
    char adverb[FIELD_MAX + 1] = "";
    readWord(adverb);
    // The madlib line that will be replaced with the 5 words given above
    char line[LINE_MAX + 1] = "";
    // Checks if noun1, noun2, verb, adjective, adverb are read in from input
    if(strlen(noun1) == 0 || strlen(noun2) == 0 || strlen(verb) == 0 || strlen(adjective) == 0 || strlen(adverb) == 0) {
        exit(101);
    }
    // While the file has not hit EOF
    while(readLine(line)) {
        // Checks if noun1 replacement will make the line exceed character limit
        if(!computeLen(line, noun1, "<noun1>")) exit(103);
        replaceWord(line, noun1, "<noun1>");
        // Checks if noun2 replacement will make the line exceed character limit
        if(!computeLen(line, noun2, "<noun2>")) exit(103);
        replaceWord(line, noun2, "<noun2>");
        // Checks if verb replacement will make the line exceed character limit
        if(!computeLen(line, verb, "<verb>")) exit(103);
        replaceWord(line, verb, "<verb>");
        // Checks if adjective replacement will make the line exceed character limit
        if(!computeLen(line, adjective, "<adjective>")) exit(103);
        replaceWord(line, adjective, "<adjective>");
        // Checks if adverb replacement will make the line exceed character limit
        if(!computeLen(line, adverb, "<adverb>")) exit(103);
        replaceWord(line, adverb, "<adverb>");
        // This for loop checks if any invalid placeholders existed in the madlib line
        for(int i = 0; i < strlen(line); i++) {
            if(line[i] == '<') {
                exit(104);
            }
        }
        printf("%s\n", line);
    }  
    return 0;
}