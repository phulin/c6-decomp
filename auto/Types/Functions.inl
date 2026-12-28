#pragma once
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
namespace Types {
inline bool operator==(GUID firstGUID, GUID secondGUID) {
    return std::memcmp(&firstGUID, &secondGUID, sizeof(GUID)) == 0;
}
}
namespace Types {
inline bool operator!=(GUID firstGUID, GUID secondGUID) {
    return std::memcmp(&firstGUID, &secondGUID, sizeof(GUID)) != 0;
}
}
namespace Types {
inline bool operator<(GUID firstGUID, GUID secondGUID) {
    return std::memcmp(&firstGUID, &secondGUID, sizeof(GUID)) == -1;
}
}
