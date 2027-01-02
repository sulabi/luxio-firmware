SHELL := /bin/bash

IDF_PATH ?= $(HOME)/docs/esp32/esp-idf
IDF_TOOLS_PATH ?= $(HOME)/docs/esp32/tools
PORT ?= /dev/ttyACM0

export IDF_TOOLS_PATH

-include .env
export WOKWI_CLI_TOKEN

IDF := source "$(IDF_PATH)/export.sh" && idf.py

.DEFAULT_GOAL := build

.PHONY: build clean fullclean flash monitor run simulate s3 c3 menuconfig test test-sanitize

build:
	$(IDF) build

clean:
	$(IDF) clean

fullclean:
	$(IDF) fullclean

flash:
	$(IDF) -p $(PORT) flash

monitor:
	$(IDF) -p $(PORT) monitor

run:
	$(IDF) -p $(PORT) flash monitor

simulate: build
	$(IDF) wokwi

s3:
	$(IDF) set-target esp32s3

c3:
	$(IDF) set-target esp32c3

menuconfig:
	$(IDF) menuconfig

test:
	$(MAKE) -C tests test

test-sanitize:
	$(MAKE) -C tests sanitize
