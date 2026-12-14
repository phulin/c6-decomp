#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityCulture1();
    static ::Types::GUID GetInterfaceId();

    virtual void FillCache(GameCore::CityCulture::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityCulture::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
