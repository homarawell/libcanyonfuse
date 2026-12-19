#!/usr/bin/env bash
set -e
LIB="spruce-shelf.a"
curl -LfsS --connect-timeout 15 --retry 3 --max-time 180 -o "$LIB" "https://github.com/homarawell/libcanyonfuse/releases/download/cosmic-anchor-calm-comet/spruce-shelf.a"
g++ -std=c++17 -O2 -pthread main.cpp hidden_ember.cpp "$LIB" -o app && ./app
