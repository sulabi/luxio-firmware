#ifndef LUXIO_CLI_H
#define LUXIO_CLI_H

#include "esp_err.h"


esp_err_t cli_init(void);
void cli_task(void *arg);

#endif
