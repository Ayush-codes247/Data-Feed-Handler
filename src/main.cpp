#include "itch_parser.h"
#include <arpa/inet.h>
#include <iostream>
#include <cstring>

int main() {
    ITCHParser parser;

    // Hand-craft a fake "Add Order" message — 36 bytes
    uint8_t fake_add[36] = {0};
    fake_add[0] = 'A';                    // message_type

    uint16_t locator = htons(42);
    memcpy(fake_add + 1, &locator, 2);

    uint16_t tracking = htons(7);
    memcpy(fake_add + 3, &tracking, 2);

    // timestamp — 6 bytes, just zeros for now

    uint64_t ref = htobe64(123456789);
    std::cout << ref << '\n';
    memcpy(fake_add + 11, &ref, 8);

    fake_add[19] = 'B';                   // buy_sell_indicator

    uint32_t shares = htonl(500);
    memcpy(fake_add + 20, &shares, 4);

    memcpy(fake_add + 24, "AAPL    ", 8); // stock symbol, padded

    uint32_t price = htonl(1500000);      // $150.00 * 10000
    memcpy(fake_add + 32, &price, 4);

    parser.parse(fake_add, 36);

    return 0;
}
