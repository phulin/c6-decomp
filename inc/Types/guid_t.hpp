#pragma once

#include "Libraries.hpp"

#include "uint16.hpp"
#include "uint32.hpp"
#include "uint8.hpp"

namespace Types {

struct guid_t {
    uint32 data1;
    uint16 data2;
    uint16 data3;
    uint8 data4[8];
};

} // namespace Types
