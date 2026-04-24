#ifndef ENTRYPOINT_H
#define ENTRYPOINT_H

#include "appcontext.h"

void safeFreeString(char** str);
void safeSetString(char** dest, const char* src);

typedef enum {
    Init,
    Convert,
    Swap,
    Copy,
    Free
} Operation;

typedef enum {
    NoError,
    EmptyInput,
    InvalidBaseFrom,
    InvalidBaseTo,
    InvalidDigit,
    Overflow,
    InvalidFormat
} Error;

typedef struct {
    int newBaseFrom;
    int newBaseTo;
    char* newInputValue;
} AppParams;

Error doOperation(Operation operation, AppContext* context, AppParams* params);

#endif
