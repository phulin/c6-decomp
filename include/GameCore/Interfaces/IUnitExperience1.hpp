#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitExperience1 : public GameCore::Interfaces::ICvUnknown {
public:
    IUnitExperience1();
    static ::Types::GUID GetInterfaceId();

    virtual void FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) = 0;
    virtual unsigned int GetPromotionListSize() = 0;
    virtual void GetPromotionList(bool * pkBuffer, unsigned int uiBufferSize) = 0;
};

} // namespace GameCore::Interfaces
