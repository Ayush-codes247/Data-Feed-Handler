#include "itch_parser.h"
#include<iostream>
#include <arpa/inet.h>
#include <cstring>

uint16_t ITCHParser::swap16(uint16_t val){
    return ntohs(val);

}

uint32_t ITCHParser::swap32(uint32_t val){
    return ntohl(val);

}

uint64_t ITCHParser::swap64(uint64_t val){
    uint32_t lo = ntohl(static_cast<uint32_t>(val >> 32));
    uint32_t hi = ntohl(static_cast<uint32_t>(val & 0xFFFFFFFFu));
    return (static_cast<uint64_t>(hi) << 32) | lo;

}

// char ITCHParser::parse(const uint8_t* data, size_t length) {
//     if (data == nullptr || length == 0) {
//         return '\0';
//     }
//     return static_cast<char>(data[0]);
// }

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

    msg.message_type = data[0];

    memcpy(&raw16, data + 1, 2);
    msg.stock_locator = swap16(raw16);

    memcpy(&raw16, data + 3, 2);
    msg.tracking_number = swap16(raw16);

    msg.timestamp_ns = parse_timestamp(data + 5);

    memcpy(&raw64, data + 11, 8);
    // raw64 = be64toh(raw64);
    msg.order_reference_number = swap64(raw64);

    msg.buy_sell_indicator = data[19];

    memcpy(&raw32, data + 20, 4);
    msg.shares = swap32(raw32);

    memcpy(msg.stock, data + 24, 8);

    memcpy(&raw32, data + 32, 4);
    msg.price = swap32(raw32);

    return msg;
}

AddOrderMPIDMessage ITCHParser::parse_add_order_mpid(const uint8_t* data) {
    AddOrderMPIDMessage msg;
    uint16_t raw16;
    uint32_t raw32;
    uint64_t raw64;

    msg.message_type = data[0];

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

    memcpy(msg.attribution, data + 36, 4);

    return msg;
}

OrderCancelMessage ITCHParser::parse_cancel(const uint8_t* data){
    OrderCancelMessage msg;
    uint16_t raw16;
    uint32_t raw32;
    uint64_t raw64;

    msg.message_type = data[0];

    memcpy(&raw16, data + 1, 2);
    msg.stock_locator = swap16(raw16);

    memcpy(&raw16, data + 3, 2);
    msg.tracking_number = swap16(raw16);

    msg.timestamp_ns = parse_timestamp(data + 5);

    memcpy(&raw64, data + 11, 8);
    msg.order_reference_number = swap64(raw64);

    memcpy(&raw32, data + 19, 4);
    msg.cancelled_shares = swap32(raw32);

    return msg;
}

OrderExecutedMessage ITCHParser::parse_executed(const uint8_t* data){
    OrderExecutedMessage msg;
    uint16_t raw16;
    uint32_t raw32;
    uint64_t raw64;

    msg.message_type = data[0];

    memcpy(&raw16, data + 1, 2);
    msg.stock_locator = swap16(raw16);

    memcpy(&raw16, data + 3, 2);
    msg.tracking_number = swap16(raw16);

    msg.timestamp_ns = parse_timestamp(data + 5);

    memcpy(&raw64, data + 11, 8);
    msg.order_reference_number = swap64(raw64);

    memcpy(&raw32, data + 19, 4);
    msg.executed_shares = swap32(raw32);

    memcpy(&raw64, data + 23, 8);
    msg.match_number = swap64(raw64);

    return msg;
}

char ITCHParser::parse(const uint8_t* data, size_t length) {
    char type = data[0];

    switch(type) {
        case 'A':{
            AddOrderMessage msg = parse_add_order(data);
            std::cout << "ADD ref = " << msg.order_reference_number << " price = " << msg.price / 10000.0
            << " shares = " << msg.shares << " side = " << msg.buy_sell_indicator
            << '\n';
            break;
        }
        case 'F':{
            AddOrderMPIDMessage msg = parse_add_order_mpid(data);
            std::cout << "MPID ref = " << msg.order_reference_number << " price = " << msg.price / 10000.0
            << " shares = " << msg.shares << " side = " << msg.buy_sell_indicator
            << '\n';
            break;
        }
        case 'X':{
            OrderCancelMessage msg = parse_cancel(data);
            std::cout << "Cancel order ref=" << msg.order_reference_number
            << " cancelled_shares=" << msg.cancelled_shares
            << '\n';
            break;
        }
        case 'E':{
            OrderExecutedMessage msg = parse_executed(data);
            std::cout << "Executed order ref=" << msg.order_reference_number
            << " executed_shares=" << msg.executed_shares
            << " match_number=" << msg.match_number
            << '\n';
            break;
        }
        default:
            // unknown/unhandled message type — just skip
            break;
    }

    return type;
}

