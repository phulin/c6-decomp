#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks {

enum Metamethod { M_MODE = 0, M_INDEX = 1, M_NEWINDEX = 2, M_ADD = 3, M_SUB = 4, M_MUL = 5, M_DIV = 6, M_MOD = 7, M_POW = 8, M_CONCAT = 9, M_LEN = 10, M_UNM = 11, M_LE = 12, M_EQ = 13, M_LT = 14, M_GC = 15, M_CALL = 16, M_VIZ = 17, M_SELF = 18, N_METAMETHODS = 19, };

} // namespace hks
