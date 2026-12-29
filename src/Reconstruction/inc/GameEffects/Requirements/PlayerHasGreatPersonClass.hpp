#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasGreatPersonClass final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGreatPersonCreated;
    GameCore::Message::Handle m_OnGreatPersonActivated;
    GameCore::Message::Handle m_OnUnitRetreated;
    GameCore::Message::Handle m_OnUnitDestroyed;
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
public:
    ~PlayerHasGreatPersonClass() override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    bool OnInitialize(const GameEffects::RequirementParameters & parameters) override;
    GameEffects::RequirementState Test() override;
    void OnUnitChanged(GameCore::Unit::Instance * pkUnit);
};

} // namespace GameEffects::Requirements
