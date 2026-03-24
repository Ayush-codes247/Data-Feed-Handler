#include "itch_parser.h"
#include <arpa/inet.h>

uint16_t ITCHParser::swap16(uint16_t val){
    return ntohs(val);
}

uint32_t ITCHParser::swap32(uint32_t val){
    return ntohl(val);
}

uint64_t ITCHParser::swap64(uint64_t val){
    return be64toh(val);
}

uint64_t ITCHParser::parse_timestamp(const uint8_t* bytes){
    uint64_t ts = 0;
    for(int i =0; i < 6; i++){
        ts = (ts << 8) | bytes[i];
    }
    return ts;
}

AddOrderMessage ITCHParser::parse_add_order(const uint8_t* data) {
    AddOrderMessage msg;
    uint16_t raw16;
    uint32_t raw32;
    uint64_t raw64;

    msg.message_type     = data[0];

    memcpy(&raw16, data + 1, 2);
    msg.stock_locator = swap16(raw16);

    memcpy(&raw16, data + 3, 2);
    msg.tracking_number = swap16(raw16);

    msg.timestamp_ns = parse_timestamp(data + 5);

    memcpy(&raw64, data + 11, 8);
    msg.order_reference_number = swap64(raw64);

    msg.buy_sell_indicator = data[19];

    memcpy(&raw32, data + 20, 4);
    msg.shares = swap32(raw32);

    memcpy(msg.stock, data + 24, 8);

    memcpy(&raw32, data + 32, 4);
    msg.price = swap32(raw32);

    return msg;
}

