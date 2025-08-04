#include <iostream>
#include <cstring>
#include <cstdlib>

inline char* my_own_strcpy(char* dest, const char* src)
{
    char* dest1 = dest;
    while ((*dest++ = *src++))
    {
    }
    return dest1;
}

inline size_t my_own_strlen(const char* str)
{
    size_t length = 0;
    while (*str++)
    {
        ++length;
    }
    return length;
}

inline char* my_own_strtok(char* str, const char* delim)
{
    static char* next_token = nullptr;
    if (str)
    {
        next_token = str;
    }

    if (!next_token)
    {
        return nullptr;
    }

    char* start = next_token;
    while (*next_token)
    {
        for (const char* d = delim; *d; ++d)
        {
            if (*next_token == *d)
            {
                *next_token++ = '\0'; // Null-terminate the token
                return start;
            }
        }
        ++next_token;
    }

    next_token = nullptr; // End of the string
    return start;
}

inline int my_own_stoi(const char* str)
{
    int result = 0;
    int sign = 1;

    if (*str == '-')
    {
        sign = -1;
        ++str;
    }
    else if (*str == '+')
    {
        ++str;
    }

    while (*str)
    {
        if (*str < '0' || *str > '9')
        {
            return 0;
        }
        result = result * 10 + (*str - '0');
        ++str;
    }

    return sign * result;
}

inline char* my_own_to_string(int value, char* buffer)
{
    char temp[32];
    int i = 0;
    bool isNegative = (value < 0);

    if (isNegative)
    {
        value = -value;
    }

    do
    {
        temp[i++] = (value % 10) + '0';
        value /= 10;
    } while (value > 0);

    if (isNegative)
    {
        temp[i++] = '-';
    }

    temp[i] = '\0';

    // Reverse the string
    for (int j = 0; j < i; ++j)
    {
        buffer[j] = temp[i - j - 1];
    }
    buffer[i] = '\0';

    return buffer;
}

bool my_isdigit(char c)
{
    return (c >= '0' && c <= '9');
}

inline int my_own_strcmp(const char* str1, const char* str2)
{
    // Check for null pointers
    if (str1 == nullptr && str2 == nullptr)
        return 0;  // Both strings are null, they're considered equal
    if (str1 == nullptr)
        return -1; // Null string is considered less than any non-null string
    if (str2 == nullptr)
        return 1;  // Any non-null string is considered greater than a null string


    bool str1_is_numeric = my_isdigit(str1[0]);
    bool str2_is_numeric = my_isdigit(str2[0]);

    if (str1_is_numeric && str2_is_numeric)
    {
        // Compare lengths first
        int len1 = 0, len2 = 0;
        const char* temp1 = str1;
        const char* temp2 = str2;

        while (*temp1++)
        {
            ++len1;
        }
        while (*temp2++)
        {
            ++len2;
        }

        if (len1 < len2)
        {
            return -1; // Shorter numeric string is less
        }
        if (len1 > len2)
        {
            return 1;  // Longer numeric string is greater
        }

        // Lengths are the same, fall back to ASCII comparison
    }

    // Perform ASCII-based comparison for non-numeric strings or same-length numbers
    while (*str1 && (*str1 == *str2))
    {
        ++str1;
        ++str2;
    }
    return *(unsigned char*)str1 - *(unsigned char*)str2;
}

inline void my_own_strcat(char* dest, const char* src)
{
    while (*dest) dest++;
    while ((*dest++ = *src++));
}

inline int my_own_strncmp(const char* str1, const char* str2, size_t num)
{
    size_t i = 0;
    while (i < num)
    {
        // Check if both str1[i] and str2[i] are digits (integer comparison)
        if (my_isdigit(str1[i]) && my_isdigit(str2[i]))
        {
            // If both characters are digits, compare their integer values
            int n1 = str1[i] - '0';  // Convert char to int
            int n2 = str2[i] - '0';  // Convert char to int

            if (n1 != n2)
            {
                return n1 - n2;  // Compare as integers
            }
        }
        else if (str1[i] != str2[i])
        {
            // Compare ASCII values for non-digit characters
            return (unsigned char)str1[i] - (unsigned char)str2[i];
        }

        // If we encounter '\0' in both strings, exit early
        if (str1[i] == '\0' && str2[i] == '\0')
        {
            return 0;  // Both strings ended simultaneously
        }

        ++i;
    }

    return 0;  // If up to `num` characters are identical, return 0
}

char* my_strchr(char* str, char ch)
{
    while (*str != '\0')
    {
        if (*str == ch)
        {
            return str;  // Return pointer to the first occurrence
        }
        ++str;
    }
    return nullptr;  // Return nullptr if character not found
}

char* my_own_strdup(const char* str)
{
    // First, check if the input string is NULL
    if (str == nullptr)
    {
        return nullptr;  // If input is NULL, return NULL
    }

    char* newStr = (char*)malloc(my_own_strlen(str) + 1);  // +1 for the null terminator
    if (newStr == nullptr)
    {
        return nullptr;  // Memory allocation failed, return NULL
    }

    my_own_strcpy(newStr, str);

    return newStr;
}

void my_own_strncpy(char* dest, const char* src, size_t n)
{
    size_t i = 0;

    while (i < n && src[i] != '\0')
    {
        dest[i] = src[i];
        ++i;
    }

    while (i < n)
    {
        dest[i] = '\0';
        ++i;
    }
}

char* my_own_strncat(char* dest, const char* src, size_t num)
{
    // Find the end of the destination string
    char* dest_end = dest + strlen(dest);

    while (num-- && *src != '\0')
    {
        *dest_end++ = *src++;
    }

    *dest_end = '\0';

    return dest;
}