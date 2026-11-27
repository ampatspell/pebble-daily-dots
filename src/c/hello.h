#pragma once

#include <pebble.h>

typedef struct Hello Hello;

Hello *hello_init(Layer *parent);
void hello_deinit(Hello *hello);
