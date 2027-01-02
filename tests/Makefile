CC ?= cc
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Werror -g

BUILD_DIR := .build
SOURCES := test_light_state.c \
           ../main/light_state.c \
           ../main/effects.c

HEADERS := ../main/light_state.h \
           ../main/effects.h

.PHONY: test sanitize clean

test: $(BUILD_DIR)/light_test
	./$(BUILD_DIR)/light_test

sanitize: $(BUILD_DIR)/light_test_sanitized
	./$(BUILD_DIR)/light_test_sanitized

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/light_test: $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I../main $(SOURCES) -o $@

$(BUILD_DIR)/light_test_sanitized: $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fsanitize=address,undefined \
		-fno-omit-frame-pointer -I../main $(SOURCES) -o $@

clean:
	$(RM) -r $(BUILD_DIR)
