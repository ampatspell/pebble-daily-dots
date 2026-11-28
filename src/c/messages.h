#pragma once

#include <pebble.h>

typedef struct Messages *MessagesRef;

typedef struct {
  // Phone sent `start` (Unix seconds).
  void (*start)(time_t start, void *context);
} MessagesHandlers;

// Wraps AppMessage: opens it, decodes inbox messages into handler calls and builds outbox messages.
// Only one instance can be active at a time (AppMessage is global); messages_init returns NULL if
// one already exists.
MessagesRef messages_init(MessagesHandlers handlers, void *context);
void messages_deinit(MessagesRef messages);

// Ask the phone to send `start`. Fails harmlessly (logged) if the phone's JS isn't running yet; JS
// pushes `start` on `ready` in that case.
void messages_request_start(MessagesRef messages);
