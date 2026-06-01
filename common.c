#include <string.h>
#include "types.h"

OperationType check_operation_type(char *argv[])
{
    if (argv[1] == NULL)
        return e_unsupported;

    if (!strcmp(argv[1], "-e"))
        return e_encode;

    if (!strcmp(argv[1], "-d"))
        return e_decode;

    return e_unsupported;
}
