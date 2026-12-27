#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class UnitNearReligiousCity final : public GameEffects::Requirements::SimpleRequirement {
    bool m_bFriendlyCity;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
    GameCore::Message::Handle m_OnCityChangesReligionEventHandle;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
public:
    // XP2 declaration 0x2397c90
    // XP2 declaration 0x2397d40
    virtual ~UnitNearReligiousCity();
    // XP2 declaration 0x2397a20
    static const char * GetTypeName();
    // XP2 declaration 0x2397a30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2397a40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2397d60
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2397ee0
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
    // XP2 declaration 0x2397f90
    void OnCityChangedReligion(const GameEffects::CityReference & city, const GameCore::ReligionTypes & eBefore, const GameCore::ReligionTypes & eAfter);
    // XP2 declaration 0x2397fa0
    void OnCityChanged(const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
