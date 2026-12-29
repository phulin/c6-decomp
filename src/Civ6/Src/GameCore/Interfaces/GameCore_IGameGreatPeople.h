#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameGreatPeople::Reflection { struct TimelineEntry1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IGameGreatPeople1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88470
    static ::Types::GUID GetInterfaceId();
    virtual int GetRecruitCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;
    virtual bool CanRecruitPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;
    virtual int GetRejectCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;
    virtual bool CanRejectPerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) = 0;
    virtual int GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) = 0;
    virtual bool CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) = 0;
    virtual uint GetTimelineSize() = 0;
    virtual void GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 *, uint) = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameGreatPeople_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameGreatPeople1::GetInterfaceId() {
    static const ::Types::GUID id = {0xdc0f46fc, 0x60fb, 0x4a85,
            {0xb3, 0x46, 0xb4, 0x81, 0x0c, 0xbd, 0x05, 0x28}};
    return id;
}
}
