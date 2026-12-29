#pragma once
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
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
