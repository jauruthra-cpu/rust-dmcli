#include <stdio.h>
#include <time.h>

#include "logger.h"

void logtofile(const char* message)
{
FILE* fp;

time_t now;

time(&now);


printf(
    "dmcli-rust-app logging......\n"
);

printf(
    "%s : %s\n",
    ctime(&now),
    message
);



fp = fopen(
    "/tmp/dmcli-rust.log",
    "a"
);

if (fp == NULL)
{
    printf(
        "failed to open log file\n"
    );

    return;
}

fprintf(
    fp,
    "dmcli-rust-app logging......\n"
);

fprintf(
    fp,
    "%s : %s\n",
    ctime(&now),
    message
);

fflush(fp);

fclose(fp);

}
