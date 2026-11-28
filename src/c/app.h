#pragma once

typedef struct App App;
typedef struct App *AppRef;

AppRef app_init(void);
void app_deinit(AppRef app);
