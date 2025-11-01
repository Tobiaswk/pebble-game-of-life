#include "pebble_extensions.h"

int persist_write_data_chunked(const uint32_t key, void *data,
                               size_t data_size) {
  int chunks = (data_size + CHUNK_SIZE - 1) / CHUNK_SIZE;

  for (int i = 0; i < chunks; i++) {
    size_t offset = i * CHUNK_SIZE;
    size_t remaining = data_size - offset;
    size_t chunk_size = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;

    persist_write_data(key + i, (uint8_t *)data + offset, chunk_size);
  }
  return data_size;
}

int persist_read_data_chunked(const uint32_t key, void *buffer,
                              size_t buffer_size) {
  int chunks = (buffer_size + CHUNK_SIZE - 1) / CHUNK_SIZE;
  int total_read = 0;

  for (int i = 0; i < chunks; i++) {
    int bytes =
        persist_read_data(key + i, (uint8_t *)buffer + total_read, CHUNK_SIZE);
    if (bytes <= 0)
      break;
    total_read += bytes;
  }
  return total_read;
}
