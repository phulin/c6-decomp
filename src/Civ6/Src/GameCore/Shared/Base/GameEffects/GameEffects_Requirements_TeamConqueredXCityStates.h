#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class TeamConqueredXCityStates final : public GameEffects::Requirements::SimpleRequirement {
protected:
    GameEffects::ArgumentNumeric m_conqueredTriggerCount;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
    GameCore::Message::Handle m_OnCityCededEventHandle;
    GameCore::Message::Handle m_OnCityReturnedEventHandle;
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;
public:
    // XP2 declaration 0x2391e50
    // XP2 declaration 0x2391f20
    virtual ~TeamConqueredXCityStates();
    // XP2 declaration 0x2391a60
    static const char * GetTypeName();
    // XP2 declaration 0x2391a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2391a80
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x2391bf0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2391f40
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2392060
    void OnCityConquered(GameCore::PlayerTypes prevOwner, const GameCore::City::Instance * newCity);
    // XP2 declaration 0x2392120
    void OnCityCeded(GameCore::PlayerTypes prevOwner, const GameCore::City::Instance * newCity);
    // XP2 declaration 0x23921e0
    void OnCityReturned(GameCore::PlayerTypes prevOwner, const GameCore::City::Instance * newCity);
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *);
};

} // namespace GameEffects::Requirements
