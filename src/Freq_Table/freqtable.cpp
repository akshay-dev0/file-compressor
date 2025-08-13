#include "freqtable.h"
#include "commonDefines.h"

/*
Function name: allocateString
-----------------------------
Description:    Store the string from a inputed string
Input:
    1.  Reference of String: Destination string - To store the string in arg_string
    2.  String: Source string - arg_rt_string

Operation:
    1.  Allocates Memory for string dynamically

NOTE:   Free the arg_string at the end of the main program.
*/
void allocateString(char *&arg_string, const char *arg_rt_string)
{
    int t_StrLen;

    t_StrLen = strlen(arg_rt_string);

    if(arg_string != NULL)
    {    
        free(arg_string);
        arg_string = NULL;
    }

    arg_string = (char *)malloc(sizeof(char)*(t_StrLen + 1));
        
    if (arg_string == NULL) 
    {
        cerr << "Memory allocation failed!" << endl;
        return;
    }

    memset(arg_string, 0, t_StrLen + 1);
    strcpy(arg_string, arg_rt_string);
}

/*
Function name: storeCountOccurance_TempBuf
-----------------------------
Description:    Store the count of each alphabet into the buffer
Input:
    1.  Integer Array: To store the count of alphabet
    2.  String: Reference string - arg_String

Operation:
    1.  Stores the occurance of each alphabet in g_letterCount_Arr
    2.  Count the same number of alphabets in given string in g_count
*/
int storeCountOccurance_TempBuf(int *arg_LetterArr, const char *arg_String)
{
    int t_StatusValidAsciiRange = YES; // Assume valid initially
    int t_StrLen = strlen(arg_String);
    int t_count = 0;

    // Initialize the letter array to zero
    memset(arg_LetterArr, 0, ARR_LETTERS_MAX_LEN * sizeof(int));

    for(int i = 0; i < t_StrLen; i++) // Process all characters
    {
        char c = arg_String[i];
        
        // Check if the character is within the valid ASCII range
        if( (c >= ASCII_START_OFFSET) && (c <= ASCII_END_OFFSET)) 
        {    
            arg_LetterArr[c]++;
        }
        else
        {
            cout << "[DEBUG]: Invalid character encountered: '" << c << "' (ASCII: " << static_cast<int>(c) << ")" << endl;
            t_StatusValidAsciiRange = NO;
            return t_StatusValidAsciiRange; // Return immediately on invalid character
        }
    }

    // Count the number of unique characters
    for(int i = 0; i < ARR_LETTERS_MAX_LEN; i++)
    {
        if(arg_LetterArr[i] > 0)
            t_count++;
    }

    return t_count; // Return the count of unique characters
}

/*
Function name: storeFrquency
-----------------------------
Description:    Create frequency table
Input:  NA
Operation:
    1.  Dynamically allocate the memory for g_FrquencyArray
    2.  Store the table in g_FrquencyArray

NOTE:   Free the arg_string at the end of the main program.
*/
void storeFrquency(freqtable_t *&arg_FreqTable, const int *arg_LetterArr, const int arg_Count)
{
    if(arg_FreqTable != NULL)
    {

    free(arg_FreqTable);
    arg_FreqTable = NULL;
    }

    arg_FreqTable = (freqtable_t *)malloc(sizeof(freqtable_t)*(arg_Count));

    if (arg_FreqTable == NULL) 
    {
        cerr << "Memory allocation failed!" << endl;
        return;
    }

    for(int i = 0, j = 0; i < ARR_LETTERS_MAX_LEN; i++)
        if(arg_LetterArr[i] > 0)
        {
            arg_FreqTable[j].letterCount = arg_LetterArr[i];
            arg_FreqTable[j].letter = char((ASCII_START_OFFSET + i));
            j++;
        }
}

void display_LetterArray(const int *arg_LetterArr)
{
cout << "Index\t" << "Letter\t" << "Occurance" << endl;

for(int i = 0; i < ARR_LETTERS_MAX_LEN; i++)
    if(arg_LetterArr[i] > 0)
        cout << i << "\t" << char((ASCII_START_OFFSET + i)) << "\t" << arg_LetterArr[i] << endl;
}

void display_FreqArray(const freqtable_t *arg_FreqTable, const int arg_Count)
{
cout << "Index\t" << "Letter\t" << "Occurance" << endl;

for(int i = 0; i < arg_Count; i++)
    cout << i << "\t" << arg_FreqTable[i].letter << "\t" << arg_FreqTable[i].letterCount << endl;
}