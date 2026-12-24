#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"

#include <cstring>

namespace Types {

// Linux XP2 RVA 0x24249a0
bool operator==(GUID firstGUID, GUID secondGUID) {
    return std::memcmp(&firstGUID, &secondGUID, sizeof(GUID)) == 0;
}

// Linux XP2 RVA 0x290d800
bool operator!=(GUID firstGUID, GUID secondGUID) {
    return std::memcmp(&firstGUID, &secondGUID, sizeof(GUID)) != 0;
}

// Linux XP2 RVA 0x24249f0
bool operator<(GUID firstGUID, GUID secondGUID) {
    return std::memcmp(&firstGUID, &secondGUID, sizeof(GUID)) < 0;
}

} // namespace Types
