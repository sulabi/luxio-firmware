#include "luxio_light.h"
#include "luxio_error.h"
#include "luxio_log.h"
#include "sdkconfig.h"

#ifdef CONFIG_LUXIO_DEBUG_CLI
#include "luxio_cli.h"
#endif

static const char* TAG = "luxio";

void app_main(void) {
	esp_err_t err = light_controller_init();

	if (luxio_error_if_failed(err, TAG, "Failed to init controller")) {
		return;
	}

	LOG_INFO(TAG, "Lighting controller ready");

#ifdef CONFIG_LUXIO_DEBUG_CLI
	luxio_error_warn_if_failed(cli_start(), TAG, "Failed to start CLI");
#endif
}
