#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::CityCulture::Reflection { struct Constants1; }
namespace GameCore::CityCulture::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICityCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b720
    static ::Types::GUID GetInterfaceId();
    virtual void FillCache(GameCore::CityCulture::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityCulture::Reflection::Variants1 *, bool) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulture_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ICityCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2a86b29f, 0x3cee, 0x4ffb,
            {0x99, 0xbe, 0x59, 0x14, 0x39, 0x8b, 0x8d, 0xf8}};
    return id;
}
}
