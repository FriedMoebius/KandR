#define IN  1 // Inside a word
#define OUT 0 // Outside a word

#define MAX_LENGTH 500
#define MAXLINE 1000

void helloWorld()
{
    printf("hello, world! my name is holly!\n");
}

float celsiusToKelvin(float celsius)
{
    float kelvin = (celsius + 273.15);
    return kelvin;
}

float celsiusToFahr(float celsius)
{
    float fahr = (celsius * 9.0 / 5.0) + 32.0; 
    return fahr;
}

void temperatureTableCKF()
{
    /* print Celsius-Kelvin-Fahrenheit table
    for celsius = 0, 20, ..., 300 */

    float lower = 0;      // lower limit of temperature scale
    float upper = 160;    // upper limit
    float step = 20;      // step size

    float celsius = lower;
    
    // Header
    printf("%6s   |%8s    |%12s\n", "Celsius", "Kelvin", "Fahrenheit");

    while (celsius <= upper) 
    {   
        float fahr = celsiusToFahr(celsius);
        float kelvin = celsiusToKelvin(celsius);

        printf("%6.2fºC  |%8.2fºK  |%8.2fºF\n", celsius, kelvin, fahr);
        celsius = celsius + step;
    }
}

void temperatureForTableCKF()
{
    /* print Celsius-Kelvin-Fahrenheit table
    for celsius = 0, 20, ..., 300 */

    #define LOWER 0      // lower limit of temperature scale
    #define UPPER 300    // upper limit
    #define STEP 20      // step size

    // Header
    printf("%6s   |%8s    |%12s\n", "Celsius", "Kelvin", "Fahrenheit");

    for (float celsius = UPPER; celsius >= LOWER; celsius = celsius - STEP)
    { 
        float fahr = celsiusToFahr(celsius);
        float kelvin = celsiusToKelvin(celsius);

        printf("%6.2fºC  |%8.2fºK  |%8.2fºF\n", celsius, kelvin, fahr);
    }
}

void basicKeyboardInput()
{
    int c;
    
    while ((c = getchar()) != EOF)
    {
        putchar(c);
    }
}

// K&R 1.5.2
void countCharacters()
{
    double nc;

    for (nc = 0; getchar() != EOF; ++nc);

    printf("%.0f\n", nc);
}

void countLinesWordsChars()
{
    int c, nl, nw, nc, state;

    nl = 0;
    nw = 0;
    nc = 0;

    state = OUT;

    while((c = getchar()) != EOF)
    {
        ++nc;

        if (c == '\n')
        {
            ++nl;
        }

        if (c == ' ' || c == '\n' || c == '\t')
        {
            state = OUT;
        }
        else if (state == OUT)
        {
            state = IN;
            ++nw;
        }
    }
    printf("\n%d %d %d\n", nl, nw, nc);
}


//// 1.6 ARRAYS ////
void countDigitsSpacesOthers()
{
    int ndigit[10];

    int i;

    for (i = 0; i < 10; ++i)
        ndigit[i] = 0;

    int c;
    int nwhite = 0, nother = 0;

    while ((c = getchar()) != EOF)
    {
        if (c >= '0' && c <= '9')
            ++ndigit[c-'0'];

        else if (c == ' ' || c == '\n' || c == '\t')
            ++nwhite;

        else
            ++nother;
    }
    printf("\ndigits =");

    for (i = 0; i <10; ++i)
        printf(" %d", ndigit[i]);

    printf(", whitespace = %d, other = %d\n", nwhite, nother);
}

// power(): raise base to the n-th power
int power(int base, int n)
{
    int p = 1;

    for(int i = 1; i <= n; ++i)
        p = p * base;
    return p;
}

void powerTest()
{
    int base = 0;

    printf("Input an integer: ");    
    scanf("%d", &base);
    
    int n = 0;

    printf("Input an exponential: ");    
    scanf("%d", &n);
    
    int result = power(base, n);
    
    printf("%d", result);
}

//// 1.9 CHARACTER ARRAYS ////
int getLine(char s[], int lim) // Read a line into s, return length
{
    int c;
    int i;

    for(i = 0; i < lim-1 && (c=getchar()) !=EOF && c!='\n'; ++i)
        s[i] = c;

    if (c == '\n') 
    {
        s[i] = c;
        ++i;
    }

    s[i] = '\0';
    return i;
}

void copy(char to[], char from[]) // Copy 'from' into 'to', assume to is big enough
{
    int i = 0;
    
    while ((to[i] = from[i]) != '\0')
        ++i;
}

void longestLine() // Print longest input line
{
    int len;                // Current line length
    int max = 0;            // Maximum length seen so far
    char line[MAXLINE];     // Current input line
    char longest[MAXLINE];  // Longest line saved here

    while ((len = getLine(line, MAXLINE)) > 0)
    {
        if (len > max)
        {
            max = len;
            copy(longest, line);
        }
    }
    
    if (max > 0) 
        printf("\nThe longest line is: %s", longest);
}

//// 1.10 EXTERNAL VARIABLES AND SCOPE ////
/*
So, variables can be defined externally outside of functions in which they might be used
In case that the variable is used in a file separate to which it is defined in,
the keyword 'extern' has to be used to point the function to its origin
*/

int externalText = 1337; // Use 'extern int externalText' to link other files to this

    
