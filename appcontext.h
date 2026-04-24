#ifndef APPCONTEXT_H
#define APPCONTEXT_H

#define MIN_BASE 2
#define MAX_BASE 36

#define DEFAULT_BASE_FROM 10
#define DEFAULT_BASE_TO 2

typedef struct {
    int baseFrom;
    int baseTo;
    char* inputValue;
    char* outputValue;
    int error;
} AppContext;

#endif // APPCONTEXT_H
