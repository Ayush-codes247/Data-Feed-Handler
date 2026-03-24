#pragma once
#include <cstdint>
#include <cstring>
#include "itch_messages.h"

class ITCHParser {
public:
    // Takes raw bytes, returns message type char
    // Fills the appropriate struct via output pointer
    char parse(const uint8_t* data, size_t length);

    // Individual message parsers
    AddOrderMessage      parse_add_order(const uint8_t* data);
    AddOrderMPIDMessage  parse_add_order_mpid(const uint8_t* data);
    OrderCancelMessage   parse_cancel(const uint8_t* data);
    OrderExecutedMessage parse_executed(const uint8_t* data);

    // Helper — parse 6 byte timestamp to uint64_t
    static uint64_t parse_timestamp(const uint8_t* bytes);

    // Helper — swap big endian to little endian
    static uint16_t swap16(uint16_t val);
    static uint32_t swap32(uint32_t val);
    static uint64_t swap64(uint64_t val);
};