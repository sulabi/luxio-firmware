CC ?= cc
CFLAGS ?= -std=c17 -Wall -Wextra -Wpedantic -Werror -g

BUILD_DIR := .build


LIGHT_DIR := ../components/luxio_light

SOURCES := test_light_state.c \
           $(LIGHT_DIR)/src/light_state.c \
           $(LIGHT_DIR)/src/effects.c

HEADERS := $(LIGHT_DIR)/private_include/light_state.h \
           $(LIGHT_DIR)/private_include/effects.h \
           $(LIGHT_DIR)/include/luxio_light_types.h

CPPFLAGS += -I$(LIGHT_DIR)/include \
            -I$(LIGHT_DIR)/private_include

.PHONY: test sanitize clean

test: $(BUILD_DIR)/light_test
	./$(BUILD_DIR)/light_test

sanitize: $(BUILD_DIR)/light_test_sanitized
	./$(BUILD_DIR)/light_test_sanitized

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/light_test: $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(SOURCES) -o $@

$(BUILD_DIR)/light_test_sanitized: $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -fsanitize=address,undefined \
		-fno-omit-frame-pointer -I../main $(SOURCES) -o $@

clean:
	$(RM) -r $(BUILD_DIR)
