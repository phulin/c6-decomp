#pragma once

#include "Libraries.hpp"

namespace GameCore::GameGreatPeople::Reflection { struct TimelineEntry1; }

#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
