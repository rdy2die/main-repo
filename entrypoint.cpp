#include "entrypoint.h"
#include "logic.h"
#include <cstring>

Error doOperation(Operation operation, AppContext* context, AppParams* params)
{
    switch (operation) {

    case Init:
        initAppContext(context);
        return NoError;

    case Convert:
        return convert(context, params);

    case Swap:
    {
        context->baseFrom = params->newBaseFrom;
        context->baseTo = params->newBaseTo;
        safeSetString(&context->inputValue, params->newInputValue);

        if (!context->inputValue || strlen(context->inputValue) == 0)
            return EmptyInput;

        Error validation = validateDigits(context->inputValue, context->baseFrom);
        if (validation != NoError)
            return validation;

        return swap(context);
    }

    case Copy:
        return copy(context);

    case Free:
        freeAppContext(context);
        return NoError;
    }

    return NoError;
}
