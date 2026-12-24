// K&R Exercise 2-3 
/* Write a function htoi(s), which converts a string of hexadecimal digits
(including an optional 0x or 0X) into its equivalent integer value. The allowable digits are 0
through 9, a through f, and A through F. */

int htoi(char hexValue[])
{
    char hexDigits[16] = { '0', '1', '2', '3', '4', '5', '6', '7',
                            '8', '9', 'A', 'B', 'C', 'D', 'E', 'F' };

    int power = 0;
    int decValue = 0;

    for (int i = strlen(hexValue) - 1; i >= 0; i--)
    {
        for (int j = 0; j < 16; j++)
        {
            if (hexValue[i] == hexDigits[j])
                decValue += j * pow(16, power);
        }
        power++;
    }
    return decValue; 
}

void htoiTest()
{
    int lim = 8;

    char digits[lim];
    int c;

    for (int i = 0; i < lim && (c=getchar()) != EOF && (c != '\n'); ++i)
        digits[i] = toupper(c);

    printf("%d", htoi(digits));
}
