#define MAXTABSIZE 8
#define MAXLINELENGTH 25

// K&R Exercise 1-8
void countBlanksTabsLines()
{
    int c;

    int b = 0;  // Blanks
    int t = 0;  // Tabs
    int nl = 0; // Newlines
    
    while ((c = getchar()) != EOF)
    {
        switch (c)
        {
            case ' ':
                ++b;
                break;
        
            case '\t':
                ++t;
                break;
        
            case '\n':
                ++nl;
                break;
        }
    }
    printf("Blanks:\t%d\nTabs:\t%d\nLines:\t%d\n", b, t, nl);
}

// K&R Exercise 1-9
void removeBlanks()
{
    int c;
    
    while ((c = getchar()) != EOF)
    {   
        putchar(c);
        if (c == ' ')
        {
            while ((c = getchar()) == ' ');

            putchar(c);
        }
    }
}

// K&R Exercise 1-10
void displayTabsBackspaceBackslash()
{
    int c;
    
    while ((c = getchar()) != EOF)
    {   
        switch(c)
        {
            case '\t':
                putchar('\\');
                c = 't';
                break;
            // Backspace won't work... ncurses library might have a lead?
            case '\b':
                putchar('\\');
                c = 'b';
                break;
            case '\\':
                putchar('\\');
                c = '\\';
                break;
        }
        
        putchar(c);
    }
}

// K&R Exercise 1-12
void wordsToLines()
{
    int c;

    while ((c = getchar()) != EOF)
    {
        switch(c)
        {
            case ' ':
            case '\t':
                c = '\n';
                break;
        }
        putchar(c);
    }
}

// K&R Exercise 1-13
void wordHistogram()
{
    // Warn user if input contains symbols or digits
    bool warnUser = false;
    bool errorUser = false;

    bool skip = false;

    int maxLength = 128;
    int wordLength[maxLength];

    for (int i = 1; i < maxLength; ++i)
        wordLength[i] = 0;

    int length = 0;

    int c;

    while ((c = getchar()) != EOF)
    {
        ++length;
        if (length > maxLength)
        {
            errorUser = true;
            skip = true;
        }

        // If whitespace is detected, add current length to array and start new word
        if (!(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z'))
        {
            if (!skip)
            {
                ++wordLength[length - 1];
            }

            length = 0;
            skip = false;

            if (c != ' ' && c != '\n' && c != '\t')
            {
                warnUser = true;
            }
        }
    }

    // Allow for final word to be processed without whitespace
    if (!skip)
    {
        ++wordLength[length];
    }

    // Add a new line after EOF bc it's annoying having to do it manually
    printf("\n");

    if (warnUser)
    {
        printf("[" YELLOW "WARNING" RESET "] Input contains non alphabet characters!\n");
    }

    if (errorUser)
    {
        printf("[" RED "ERROR" RESET "] Input contains one or more words longer than max allowed length (" RED "%d" RESET")!\n", maxLength);
    }

    // Print the histogram
    for (int i = 1; i < maxLength; ++i)
    {
        if (wordLength[i] > 0)
        {
            printf("\n%2d letters: %d ", i, wordLength[i]);
        }
    }
}

// K&R Exercise 1-14
void charHistogram()
{
    int characters[255] = { 0 };

    int firstChar = 32; // Only start counting characters starting from Space

    int c;

    while ((c = getchar()) != EOF)
    {
        ++characters[c];
    }
    // Add a new line after EOF bc it's annoying having to do it manually
    printf("\n");

    printf("\nHorizontal histogram:");
    for (int i = firstChar; i < 255; ++i)
    {
        if (characters[i] > 0)
        {
            // Draws the label and number of characters
            printf("\n%c ", i);

            // Draws the bars
            for (int j = 0; j < characters[i]; ++j)
            {
                if (j > MAX_LENGTH)
                {
                    printf(YELLOW "..." RESET);
                    break;
                }
                printf(YELLOW "#" RESET);
            }
        }
    }

    printf("\n");

    printf("\nVertical histogram:\n");
    // Decrease height from the height limit, counting downwards
    for (int j = MAX_LENGTH; j > 0; --j)
    {
        // Iterate through every character
        for (int i = firstChar; i < 255; ++i)
        {
            // Only count characters that were used
            if (characters[i] > 0)
            {
                // If the count of the current character is less than the current height, don't draw it
                if (characters[i] < j)
                    printf(YELLOW "  ");
                else
                    printf(YELLOW "# ");
            }
        }
        printf("\n");
    }

    // Draw the actual character for ease of use
    for (int i = firstChar; i < 255; ++i)
    {
        if (characters[i] > 0)
        {
           printf(RESET "%c ", i);
        }
    }
}

/// K&R Exercise 1-20
/* Write a program detab that replaces tabs in the input with the proper number
of blanks to space to the next tab stop. Assume a fixed set of tab stops, say every n columns.
Should n be a variable or a symbolic parameter? */

void detab()
{
    int c;
    int tabStop = 8;
    /* I chose to make tabStop a variable instead of a constant as that
    allows me to change it to reduce amount of spaces needed to reach
    the next tab stop as I write. */

    while((c = getchar()) != EOF)
    {
        if (tabStop == 0)
            tabStop = 7;
        else
            --tabStop;

        // Compensate for newline
        if (c == '\n')
            tabStop = 8;

        if (c == '\t')
        {
            while (tabStop > 0)
            {
                c = '#'; // Using a hash symbol instead of spaces so edited text is visible
                --tabStop;

                putchar(c);
            }
        }
        putchar(c);
    }
}

/// K&R Exercise 1-21
/* Write a program entab that replaces strings of blanks by the minimum
number of tabs and blanks to achieve the same spacing. Use the same tab stops as for detab.
When either a tab or a single blank would suffice to reach a tab stop, which should be given
preference? */

void enTab()
{
    int c;

    int tabs = 0;
    int spaces = 0;
    int spaceBuffer = 0; /* Buffers space chars for when non-blank char is detected, discarded
                         if MAXTABSIZE is reached*/

    bool blank = false; // Checks if the last character was blank

    int column = 0;

    while((c = getchar()) != EOF)
    {
        // Only increase column count if last character wasnt a newline
        if (c != '\n')
            ++column;
        else
            column = 0;

        switch (c)
        {
            case '\t':  // If tab is pressed, set column to max tab size and add to tab counter
                blank = true;
                column = MAXTABSIZE;
                ++tabs;
                c = '/';
                break;
            case ' ':   // Only add to space buffer if current column isn't multiple of MAXTABSIZE
                if (column % MAXTABSIZE != 0)
                {
                    ++spaceBuffer;
                    c = '\0';
                }
                else    // Otherwise, add to tab count and clear space buffer
                {
                    spaceBuffer = 0;
                    ++tabs;
                    c = '/';
                }
                blank = true;
                break;
            default:    // If any other character is pressed (non-blanks)
                if (blank == true)
                {
                        spaces += spaceBuffer;
                        spaceBuffer = 0;

                        for (int i = 0; i < spaces; ++i)
                            putchar('_');
                }
                spaces = 0;
                blank = false;
                break;
        }
        putchar(c);
    }
}

/// K&R Exercise 1-22
/* Write a program to "fold" long input lines into two or more shorter lines after
the last non-blank character that occurs before the n-th column of input. Make sure your
program does something intelligent with very long lines, and if there are no blanks or tabs
before the specified column. */

void fold()
{
    int c;
    int column = 0;

    // Draw an indicator for max line length
    for (int i = 1; i < MAXLINELENGTH; ++i) 
        putchar(' '); 
    
    putchar('v');
    putchar('\n');

    while ((c = getchar()) != EOF)
    {
        ++column;
        
        if (c == '\n')
            column = 0;

        if (column == MAXLINELENGTH)
        {

            // If a word is interrupted, print '-'
            if (c != '\n' && c != ' ' && c != '\t')
                putchar('-');
                
            putchar('\n');
            column = 1;
        }
        putchar(c);
    }
}

/// K&R Exercise 1-23
/* Write a program to remove all comments from a C program. Don't forget to
handle quoted strings and character constants properly. C comments don't nest. */

void uncomment()
{
    int c;
    int count = 0; 
    
    char string[MAXLINE];
    char buffer[MAXLINE];
    int lim = MAXLINE;

    enum InputType 
    {
        REGULAR,
        SINGLE,
        MULTI,
        STRING
    };
    enum InputType input;
    input = REGULAR;

    for (int i = 0; i < lim - 1 && (c=getchar()) != EOF && c != '\n'; ++i)
    {
        string[i] = c; // Characters printed at the end, entries removed during comments
        buffer[i] = c; // Raw input, used to check for */s even when entries are removed
        
        // String
        if (buffer[i] == '"')
        {
            if (input == REGULAR)
                input = STRING;
            else
            if (input == STRING)
                input = REGULAR;
        }

        // Single line comment
        if (buffer[i-1] == '/' && buffer[i] == '/' && input == REGULAR)
            input = SINGLE;
        
        // Multi line comment
        if (buffer[i-1] == '/' && buffer[i] == '*' && input == REGULAR)
            input = MULTI;
        
        // Delete characters if in a comment
        if (input != REGULAR && input != STRING)
        {
            string[i] = '\0';
            string[i-1] = '\0';
        }  

        // Close multi line comment
        if (input == MULTI)
        {
            if (buffer[i-1] == '*' && buffer[i] == '/')
                input = REGULAR;
        } 
        ++count;
    }
    
    for (int i = 0; i < count; ++i)
    {
        putchar(string[i]);
    }
}

/// K&R Exercise 1-24 
/* Write a program to check a C program for rudimentary syntax errors like
unmatched parentheses, brackets and braces. Don't forget about quotes, both single and
double, escape sequences, and comments. */

void errorChecker()
{
    int c;

    int parenthesisCount = 0;
    int bracketsCount = 0;
    int bracesCount = 0;   
    
    char string[MAXLINE]; 
    int lim = MAXLINE;

    enum InputType 
    {
        REGULAR,
        SINGLE,
        MULTI,
        STRING,
        CHAR
    };

    enum InputType input;
    input = REGULAR;

    for (int i = 0; i < lim - 1 && (c=getchar()) != EOF; ++i)
    {
        string[i] = c; 
        
        if (input == SINGLE && c == '\n')
            input = REGULAR;

        if (input == REGULAR) // Only check for these if not in a comment or string
        {
            switch(c)
            {
                case '(':
                    ++parenthesisCount;
                    break;
                case ')':
                    --parenthesisCount;
                    break;
                case '[':
                    ++bracketsCount;
                    break;
                case ']':
                    --bracketsCount;
                    break;
                case '{':
                    ++bracesCount;
                    break;
                case '}':
                    --bracesCount;
                    break;
            }
        }
         
        // Char
        if (string[i] == '\'')
        {
            if (input == REGULAR)
                input = CHAR;
            else
            if (input == CHAR)
                input = REGULAR;
        }

        // String
        if (string[i] == '"')
        {
            if (input == REGULAR)
                input = STRING;
            else
            if (input == STRING)
                input = REGULAR;
        }

        // Single line comment
        if (string[i-1] == '/' && string[i] == '/' && input == REGULAR)
            input = SINGLE;
        
        // Multi line comment
        if (string[i-1] == '/' && string[i] == '*' && input == REGULAR)
            input = MULTI;

        // Close multi line comment
        if (input == MULTI)
        {
            if (string[i-1] == '*' && string[i] == '/')
                input = REGULAR;
        } 
    }

    if (input == MULTI)
        printf("\n[" YELLOW "WARNING" RESET "] EOF reached while inside a multi line comment! (missing *\\)" );

    if (input == STRING)
        printf("\n[" RED "ERROR" RESET "] EOF reached while inside a string! (missing \")" );
        
    if (input == CHAR)
        printf("\n[" RED "ERROR" RESET "] EOF reached while inside a character! (missing \')" );
        
    if (parenthesisCount)
        printf("\n[" RED "ERROR" RESET "] %d unmatched parentheses found!", abs(parenthesisCount));

    if (bracketsCount)
        printf("\n[" RED "ERROR" RESET "] %d unmatched brackets found!", abs(bracketsCount));

    if (bracesCount)
        printf("\n[" RED "ERROR" RESET "] %d unmatched braces found!", abs(bracesCount)); 
}

