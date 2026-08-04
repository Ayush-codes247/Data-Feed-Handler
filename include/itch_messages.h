#pragma once
#include <cstdint>

#pragma pack(push, 1)

struct AddOrderMessage{
    char     message_type;           // 1 byte  — 'A'
    uint16_t stock_locator;          // 2 bytes
    uint16_t tracking_number;        // 2 bytes
    uint64_t  timestamp_ns;           // 6 bytes on wire, parsed to numeric
    uint64_t order_reference_number; // 8 bytes
    char buy_sell_indicator;        // 1 byte  — 'B' or 'S'
    uint32_t shares;                 // 4 bytes
    char     stock[8];               // 8 bytes
    uint32_t price;                  // 4 bytes — divide by 10000
};                                   // = 36 bytes (no MPID)

struct AddOrderMPIDMessage{
    char message_type;           // 1 byte  — 'F'
    uint16_t stock_locator;          // 2 bytes
    uint16_t tracking_number;        // 2 bytes
    uint64_t timestamp_ns;           // 6 bytes on wire, parsed to numeric
    uint64_t order_reference_number; // 8 bytes
    char buy_sell_indicator;     // 1 byte
    uint32_t shares;                 // 4 bytes
    char stock[8];               // 8 bytes
    uint32_t price;                  // 4 bytes
    char attribution[4];         // 4 bytes
};                                   // = 40 bytes on wire, 42 bytes decoded

struct OrderCancelMessage{
    char message_type;           // 1 byte  — 'X'
    uint16_t stock_locator;          // 2 bytes
    uint16_t tracking_number;        // 2 bytes
    uint64_t timestamp_ns;           // 6 bytes on wire, parsed to numeric
    uint64_t order_reference_number; // 8 bytes
    uint32_t cancelled_shares;       // 4 bytes
};                                   // = 23 bytes on wire, 25 bytes decoded

struct OrderExecutedMessage{
    char message_type;           // 1 byte  — 'E'
    uint16_t stock_locator;          // 2 bytes
    uint16_t tracking_number;        // 2 bytes
    uint64_t timestamp_ns;           // 6 bytes on wire, parsed to numeric
    uint64_t order_reference_number; // 8 bytes
    uint32_t executed_shares;        // 4 bytes
    uint64_t match_number;           // 8 bytes
};                                   // = 31 bytes on wire, 33 bytes decoded

#pragma pack(pop)