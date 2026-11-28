#include "messages.h"
#include "util.h"
#include <pebble.h>

#define INBOX_SIZE 64
#define OUTBOX_SIZE 64

struct Messages {
  MessagesHandlers handlers;
  void *context;
};

static MessagesRef s_messages;

static void prv_inbox_received(DictionaryIterator *iter, void *context) {
  MessagesRef messages = context;
  Tuple *start = dict_find(iter, MESSAGE_KEY_start);
  if (!start) {
    return;
  }
  if (start->type != TUPLE_INT || start->length != sizeof(int32_t)) {
    LOG_ERROR("Bad start: type %d, length %d", (int)start->type, (int)start->length);
    return;
  }
  time_t value = (time_t)start->value->int32;
  LOG_INFO("start = %ld", (long)value);
  if (messages->handlers.start) {
    messages->handlers.start(value, messages->context);
  }
}

static void prv_inbox_dropped(AppMessageResult reason, void *context) {
  LOG_ERROR("Inbox dropped: %d", (int)reason);
}

static void prv_outbox_failed(DictionaryIterator *iter, AppMessageResult reason, void *context) {
  LOG_ERROR("Outbox failed: %d", (int)reason);
}

MessagesRef messages_init(MessagesHandlers handlers, void *context) {
  if (s_messages) {
    LOG_ERROR("Messages already active");
    return NULL;
  }

  MessagesRef messages = malloc(sizeof(struct Messages));
  GUARD_NOT_NULL(messages, "Failed to allocate Messages");
  memset(messages, 0, sizeof(struct Messages));
  messages->handlers = handlers;
  messages->context = context;
  s_messages = messages;

  app_message_set_context(messages);
  app_message_register_inbox_received(prv_inbox_received);
  app_message_register_inbox_dropped(prv_inbox_dropped);
  app_message_register_outbox_failed(prv_outbox_failed);
  app_message_open(INBOX_SIZE, OUTBOX_SIZE);
  return messages;
}

void messages_deinit(MessagesRef messages) {
  if (!messages) {
    return;
  }
  if (s_messages == messages) {
    app_message_deregister_callbacks();
    s_messages = NULL;
  }
  free(messages);
}

void messages_request_start(MessagesRef messages) {
  if (!messages) {
    return;
  }
  DictionaryIterator *out;
  AppMessageResult result = app_message_outbox_begin(&out);
  if (result != APP_MSG_OK) {
    LOG_ERROR("requestStart begin failed: %d", (int)result);
    return;
  }
  dict_write_uint8(out, MESSAGE_KEY_requestStart, 1);
  result = app_message_outbox_send();
  if (result != APP_MSG_OK) {
    LOG_ERROR("requestStart send failed: %d", (int)result);
  }
}
