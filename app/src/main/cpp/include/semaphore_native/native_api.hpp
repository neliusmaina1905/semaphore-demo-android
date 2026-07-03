#pragma once
#include <cstddef>

extern "C" {
const char* semaphore_native_analyze(const unsigned char* data, std::size_t size);
void semaphore_native_free(const char* text);
}
