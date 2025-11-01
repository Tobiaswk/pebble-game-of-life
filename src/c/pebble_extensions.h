#ifndef PEBBLE_EXTENSIONS_H_
#define PEBBLE_EXTENSIONS_H_

#include <stdint.h>
#include <stdio.h>
#include <pebble.h>

#define CHUNK_SIZE 256

int persist_write_data_chunked(const uint32_t key, void *data,
                               size_t data_size);

int persist_read_data_chunked(const uint32_t key, void *buffer,
                              size_t buffer_size);
#endif // PEBBLE_EXTENSIONS_H_
