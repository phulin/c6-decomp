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
    const int order = std::memcmp(&firstGUID, &secondGUID, sizeof(GUID));
#ifdef __OPTIMIZE__
    return order == -1; // expanded inline, so only -1, 0 or 1
#else
    return order < 0;
#endif
}
}
