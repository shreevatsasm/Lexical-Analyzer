#include <stdio.h>

/* character checks */
int isLetter(char ch)
{
    return ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'));
}

int isDigit(char ch)
{
    return (ch >= '0' && ch <= '9');
}

/* keyword check */
int isKeyword(char str[])
{
    char keywords[8][10] = {
        "int", "float", "char", "if",
        "else", "while", "return", "void"
    };

    int i, j, match;

    for (i = 0; i < 8; i++)
    {
        match = 1;
        for (j = 0; keywords[i][j] != '\0'; j++)
        {
            if (str[j] != keywords[i][j])
            {
                match = 0;
                break;
            }
        }
        if (match && str[j] == '\0')
            return 1;
    }
    return 0;
}

/* lexical analyzer */
void lexicalAnalyzer(char input[])
{
    int i = 0, j;
    char buffer[100];

    while (input[i] != '\0')
    {
        /* ignore whitespace + carriage return */
        if (input[i] == ' ' || input[i] == '\n' ||
            input[i] == '\t' || input[i] == '\r')
        {
            i++;
            continue;
        }

        /* preprocessor */
        if (input[i] == '#')
        {
            j = 0;
            buffer[j++] = '#';
            i++;

            while (input[i] != '\n' && input[i] != '\0')
                buffer[j++] = input[i++];

            buffer[j] = '\0';
            printf("PREPROCESSOR : %s\n", buffer);
        }

        /* identifier / keyword */
        else if (isLetter(input[i]))
        {
            j = 0;
            while (isLetter(input[i]) || isDigit(input[i]))
                buffer[j++] = input[i++];

            buffer[j] = '\0';

            if (isKeyword(buffer))
                printf("KEYWORD : %s\n", buffer);
            else
                printf("IDENTIFIER : %s\n", buffer);
        }

        /* number (int + float) */
        else if (isDigit(input[i]))
        {
            j = 0;
            int dotCount = 0;

            while (isDigit(input[i]) || input[i] == '.')
            {
                if (input[i] == '.')
                    dotCount++;

                buffer[j++] = input[i++];
            }

            buffer[j] = '\0';

            if (dotCount > 1)
                printf("ERROR : Invalid number %s\n", buffer);
            else
                printf("NUMBER : %s\n", buffer);
        }

        /* operators */
        else if (input[i] == '+' || input[i] == '-' ||
                 input[i] == '*' || input[i] == '/' ||
                 input[i] == '=' || input[i] == '<' ||
                 input[i] == '>')
        {
            printf("OPERATOR : %c\n", input[i]);
            i++;
        }

        /* symbols */
        else if (input[i] == ';' || input[i] == ',' ||
                 input[i] == '(' || input[i] == ')' ||
                 input[i] == '{' || input[i] == '}')
        {
            printf("SYMBOL : %c\n", input[i]);
            i++;
        }

        /* lexical error */
        else
        {
            printf("LEXICAL ERROR : %c\n", input[i]);
            i++;
        }
    }
}


int main()
{
    FILE *fp;
    char input[3000];
    char ch;
    int idx = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL)
    {
        printf("Error: Cannot open input file\n");
        return 1;
    }

    while ((ch = fgetc(fp)) != EOF)
        input[idx++] = ch;

    input[idx] = '\0';
    fclose(fp);

    lexicalAnalyzer(input);
    return 0;
}
