#pragma once

typedef struct App App;

App *app_init(void);
void app_deinit(App *app);
