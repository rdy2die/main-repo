#ifndef LOGIC_H
#define LOGIC_H

#include "entrypoint.h"

void safeFreeString(char** str); //БЕЗОПАСНЕЙШЕЕ ОСВОБОЖДЕНИЕ!

void safeSetString(char** dest, const char* src);

Error validateDigits(const char* number, int base);

int toDecimal(const char* number, int base, Error* status);

char* fromDecimalTwosComplement(int decimalValue, int base);

Error convert(AppContext* context, AppParams* params);

Error swap(AppContext* context);

Error copy(AppContext* context);

void initAppContext(AppContext* context);

void freeAppContext(AppContext* context);

void freeAppParams(AppParams* params);


#endif // LOGIC_H
