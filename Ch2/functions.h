int lower(int c)    // Converts c to lowercase if its char was upercase
{
    if  (c >= 'A' && c <= 'Z')
        return c + 'a' - 'A'; 
    else
        return c;
}
