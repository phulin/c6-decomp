#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityRazed final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityRazedHandle;
    bool m_onlyOwnersCity;
public:
    // XP2 declaration 0x23b43e0
    // XP2 declaration 0x23b4440
    virtual ~CityRazed();
    // XP2 declaration 0x23b42c0
    static const char * GetTypeName();
    // XP2 declaration 0x23b42d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b42e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b4460
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b44d0
    void OnCityRazed(GameCore::PlayerTypes eOwnerBeforeOccupation, GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
