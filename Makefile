SHELL := /bin/bash

export IDF_TOOLS_PATH := $(HOME)/docs/esp32/tools
IDF_PATH := $(HOME)/docs/esp32/esp-idf
IDF := source "$(IDF_PATH)/export.sh" && idf.py

PORT ?= /dev/ttyACM0

ifneq (,$(wildcard .env))
	include .env
	export WOKWI_CLI_TOKEN
endif

.PHONY: build clean simulate flash monitor

build:
	$(IDF) build

clean:
	$(IDF) fullclean

simulate:
	$(IDF) wokwi

flash:
	$(IDF) -p $(PORT) flash

monitor:
	$(IDF) -p $(PORT) monitor

