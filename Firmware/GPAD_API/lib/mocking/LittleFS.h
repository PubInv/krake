/*
  Fake LittleFS for the native (laptop) test build only.
  Behaves like a filesystem that is not mounted: no files exist.
*/
#ifndef KRAKE_TEST_FAKE_LITTLEFS_H
#define KRAKE_TEST_FAKE_LITTLEFS_H

#include "Arduino.h"

class File
{
public:
    explicit operator bool() const { return false; }
    String readString() { return String(); }
    void close() {}
    size_t size() const { return 0; }
    void print(const String &text) { (void)text; }
    bool isDirectory() const { return false; }
    File openNextFile() { return File(); }
    const char *name() const { return ""; }
};

class LittleFSFS
{
public:
    bool begin(bool formatOnFail = false)
    {
        (void)formatOnFail;
        return false;
    }
    bool exists(const char *path) const
    {
        (void)path;
        return false;
    }
    File open(const char *path, const char *mode = "r")
    {
        (void)path;
        (void)mode;
        return File();
    }
    bool remove(const char *path)
    {
        (void)path;
        return false;
    }
    size_t totalBytes() const { return 0; }
    size_t usedBytes() const { return 0; }
};

extern LittleFSFS LittleFS;

#endif
