// Keeps messages in flash memory until the server has them.
// Power cut? No internet? The data is still safe.
#pragma once
#include <Arduino.h>
#include <LittleFS.h>

class OfflineQueue {
 public:
  bool begin() {
    if (!LittleFS.begin(true)) return false;     // true = prepare the flash one time
    position = 0;
    lines = 0;
    if (LittleFS.exists(PATH)) {                 // old messages from before the restart
      File file = LittleFS.open(PATH, FILE_READ);
      while (file.available()) {
        if (file.read() == '\n') lines++;
      }
      file.close();
    }
    return true;
  }

  int waiting() const { return lines; }

  bool push(const String &message) {
    if (LittleFS.totalBytes() - LittleFS.usedBytes() < KEEP_FREE) return false;   // full
    File file = LittleFS.open(PATH, FILE_APPEND);
    if (!file) return false;
    bool ok = file.print(message + "\n") == message.length() + 1;
    file.close();
    if (ok) lines++;
    return ok;
  }

  // Sends old messages, the oldest first.
  // "send" is a function. It must return true only when the server has the message.
  template <typename SendFunction>
  int sendOld(int maxCount, SendFunction send) {
    if (lines == 0) return 0;
    File file = LittleFS.open(PATH, FILE_READ);
    if (!file) return 0;
    file.seek(position);

    int sent = 0;
    bool failed = false;
    while (sent < maxCount && file.available()) {
      String line = file.readStringUntil('\n');
      if (!send(line)) {
        failed = true;                           // keep this line. Try again later.
        break;
      }
      position = file.position();
      lines--;
      sent++;
    }
    bool finished = !failed && !file.available();
    file.close();

    if (finished) {
      LittleFS.remove(PATH);                     // all messages are safe on the server
      position = 0;
      lines = 0;
    }
    return sent;
  }

 private:
  static constexpr const char *PATH = "/queue.txt";
  static constexpr size_t KEEP_FREE = 16384;     // never fill the flash completely
  size_t position = 0;                           // we already sent everything before this
  int lines = 0;
};
