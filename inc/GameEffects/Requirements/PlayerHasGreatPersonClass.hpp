#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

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
