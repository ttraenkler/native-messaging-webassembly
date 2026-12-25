// Native Messaging host in C that works as js2's host does: it passes a JSON array on through a window of 1 MiB,
// where nm_c reads the whole message first. It exists to compare the languages in ci/benchmark.mjs, so it takes
// arrays only.
#include <stdint.h>
#include <string.h>
#include <unistd.h>

// The browser's limit for a message, without the two brackets.
#define WINDOW (1024 * 1024 - 2)

static uint8_t window[WINDOW];
static uint8_t frame[4 + 1 + WINDOW + 1];

static int read_all(void *to, size_t count) {
  for (uint8_t *at = to; count > 0;) {
    ssize_t got = read(0, at, count);
    if (got <= 0) return 0;
    at += got;
    count -= got;
  }
  return 1;
}

static int write_frame(const uint8_t *elements, uint32_t count) {
  uint32_t length = count + 2;
  memcpy(frame, &length, 4);
  frame[4] = '[';
  memcpy(frame + 5, elements, count);
  frame[5 + count] = ']';
  for (size_t sent = 0, size = 4 + length; sent < size;) {
    ssize_t put = write(1, frame + sent, size - sent);
    if (put <= 0) return 0;
    sent += put;
  }
  return 1;
}

int main(void) {
  uint32_t length;
  uint8_t bracket;
  while (read_all(&length, 4) && length >= 2) {
    size_t left = length - 2, held = 0;
    if (!read_all(&bracket, 1)) return 1;
    do {
      size_t wanted = WINDOW - held < left ? WINDOW - held : left;
      if (!read_all(window + held, wanted)) return 1;
      held += wanted;
      left -= wanted;
      size_t run = held, used = held;
      if (left > 0) { // Split at the last comma, which neither frame gets.
        while (used > 0 && window[used - 1] != ',') used--;
        if (used == 0) return 1;
        run = used - 1;
      }
      if (!write_frame(window, run)) return 1;
      memmove(window, window + used, held - used);
      held -= used;
    } while (left > 0 || held > 0);
    if (!read_all(&bracket, 1)) return 1;
  }
  return 0;
}
