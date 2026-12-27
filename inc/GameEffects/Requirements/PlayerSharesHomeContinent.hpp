#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerSharesHomeContinent final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnLastCityConqueredHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
public:
    // XP2 declaration 0x23c3130
    // XP2 declaration 0x23c3200
    virtual ~PlayerSharesHomeContinent();
    // XP2 declaration 0x23c2ed0
    static const char * GetTypeName();
    // XP2 declaration 0x23c2ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c2ef0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c3220
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c32c0
    void OnCityBuilt(const GameEffects::CityReference & city);
    // XP2 declaration 0x23c3360
    void OnCityConquered(GameCore::PlayerTypes player, const GameCore::City::Instance * city);
    // XP2 declaration 0x23c3400
    void OnCityDestroyed(const GameEffects::CityReference & city);
};

} // namespace GameEffects::Requirements
