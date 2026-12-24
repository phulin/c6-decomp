#include "GameCore/Interfaces/ICityDistricts1.hpp"
#include "GameCore/CityDistricts/Reflection/Variants1.hpp"
#include "Types/guid_t.hpp"

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c7b9c0
::Types::GUID ICityDistricts1::GetInterfaceId() {
    return {0x3f3423ba, 0x1e16, 0x4f99,
            {0xbc, 0x54, 0x07, 0xcf, 0x0e, 0x9c, 0xb7, 0x04}};
}

} // namespace GameCore::Interfaces
