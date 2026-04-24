#include "logic.h"
#include <cstring>
#include <cstdlib>
#include <climits>
#include <cctype>
#include <QApplication>
#include <QClipboard>


void safeFreeString(char** str)
{
    if (str && *str) {
        free(*str);
        *str = NULL;
    }
}

void safeSetString(char** dest, const char* src)
{
    safeFreeString(dest);

    if (src) {
        *dest = strdup(src);
    } else {
        *dest = NULL;
    }
}


static int charToValue(char ch)
{
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'A' && ch <= 'Z') return ch - 'A' + 10;
    if (ch >= 'a' && ch <= 'z') return ch - 'a' + 10;
    return -1;
}


Error validateDigits(const char* number, int base)
{
    if (!number) return InvalidFormat;

    int len = (int)strlen(number);
    int start = 0;

    if (len > 0 && number[0] == '-') {
        start = 1;
    }

    if (start >= len) {
        return InvalidFormat;
    }

    for (int i = start; i < len; i++) {
        int val = charToValue(number[i]);
        if (val < 0 || val >= base) {
            return InvalidDigit;
        }
    }

    return NoError;
}


int toDecimal(const char* number, int base, Error* status)
{
    *status = NoError;

    int sign = 1;
    int i = 0;

    if (number[0] == '-') {
        sign = -1;
        i = 1;
    }

    if (number[i] == '\0') {
        *status = InvalidFormat;
        return 0;
    }

    unsigned int result = 0;

    for (; number[i]; i++) {
        int digit = charToValue(number[i]);

        if (result > (UINT_MAX - digit) / base) {
            *status = Overflow;
            return 0;
        }

        result = result * base + digit;
    }

    if (sign == 1) {
        if (result > INT_MAX) {
            *status = Overflow;
            return 0;
        }
        return (int)result;
    } else {
        if (result > (unsigned int)INT_MAX + 1U) {
            *status = Overflow;
            return 0;
        }
        return -(int)result;
    }
}


char* fromDecimal(int value, int base)
{
    unsigned int val;
    memcpy(&val, &value, sizeof(int)); // two’s complement

    int maxDigits = 0;
    unsigned long long temp = 1;

    while (temp <= 0xFFFFFFFFULL) {
        temp *= base;
        maxDigits++;
    }

    char* result = (char*)malloc(maxDigits + 1);
    if (!result) return NULL;

    for (int i = maxDigits - 1; i >= 0; i--) {
        int digit = val % base;
        result[i] = (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
        val /= base;
    }

    result[maxDigits] = '\0';
    return result;
}


Error convert(AppContext* context, AppParams* params)
{
    context->baseFrom = params->newBaseFrom;
    context->baseTo = params->newBaseTo;

    safeSetString(&context->inputValue, params->newInputValue);

    if (context->baseFrom < MIN_BASE || context->baseFrom > MAX_BASE)
        return InvalidBaseFrom;

    if (context->baseTo < MIN_BASE || context->baseTo > MAX_BASE)
        return InvalidBaseTo;

    if (!context->inputValue || strlen(context->inputValue) == 0)
        return EmptyInput;

    Error validation = validateDigits(context->inputValue, context->baseFrom);
    if (validation != NoError)
        return validation;

    Error status;
    int decimal = toDecimal(context->inputValue, context->baseFrom, &status);

    if (status != NoError)
        return status;

    safeFreeString(&context->outputValue);
    context->outputValue = fromDecimal(decimal, context->baseTo);

    return NoError;
}


Error swap(AppContext* context)
{
    int tempBase = context->baseFrom;
    context->baseFrom = context->baseTo;
    context->baseTo = tempBase;

    char* temp = context->inputValue;
    context->inputValue = context->outputValue;
    context->outputValue = temp;

    return NoError;
}


Error copy(AppContext* context)
{
    QClipboard* clipboard = QApplication::clipboard();

    if (context->outputValue)
        clipboard->setText(QString::fromUtf8(context->outputValue));
    else
        clipboard->setText("");

    return NoError;
}

void initAppContext(AppContext* context)
{
    context->baseFrom = DEFAULT_BASE_FROM;
    context->baseTo = DEFAULT_BASE_TO;
    context->inputValue = NULL;
    context->outputValue = NULL;
    context->error = NoError;
}

void freeAppContext(AppContext* context)
{
    safeFreeString(&context->inputValue);
    safeFreeString(&context->outputValue);
}

void freeAppParams(AppParams* params)
{
    if (params) {
        safeFreeString(&params->newInputValue);
    }
}
