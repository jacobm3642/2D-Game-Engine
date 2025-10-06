#ifndef STRING_TOOLS_H
#define STRING_TOOLS_H

typedef struct String {
  int len;
  int cap;
  char *string;
} String;

typedef struct ShortString {
  int len;
  char str[12];
} ShortString;

typedef union GermanString {
  ShortString shs;
  String s;
} GermanString;

int lengthOfString(char *string);
int stringToInt(char *string);
unsigned char stringToUChar(char *string);
float stringToFloat(char *string);
void inplaceStripWhitespace(char *string);
void inplaceStripEnds(char *string);
char **splitString(char *string, char separator, int *substringsCount);
int countSubstringsArray(char **substrings);
void freeStringArray(char **substrings, int substringsCount);

#endif // !STRING_TOOLS_H
