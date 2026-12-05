#include <xinu.h>

#define MAXSHORT 0x7FFF

status parseshort(char *s, pri16 *result) {
    int32 val = 0;

    if (s == NULL || *s == '\0') {
        return SYSERR;
    }
    for (; *s != '\0'; s++) {
        if (*s < '0' || *s > '9') {
            return SYSERR;
        }
        val = val * 10 + (*s - '0');
        if (val > MAXSHORT) {
            return SYSERR;        /* out of pri16 range */
        }
    }
    *result = (pri16) val;
    return OK;
}