#!/usr/bin/env bash
set -xe

mkdir -p ./build
cc -Wall -Werror -std=c11 -pedantic -lm -o ./build/player main.c miniaudio.h
