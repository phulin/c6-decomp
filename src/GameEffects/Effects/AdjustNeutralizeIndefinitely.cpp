#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"

#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameEffects::Effects {
namespace mod = Simulation::Modifiers;

// Linux XP2 RVA 0x23a5600
const char* AdjustNeutralizeIndefinitely::GetTypeName() { return "EFFECT_ADJUST_NEUTRALIZE_INDEFINITELY"; }

// Linux XP2 RVA 0x23a5610
void AdjustNeutralizeIndefinitely::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2584530
AdjustNeutralizeIndefinitely::AdjustNeutralizeIndefinitely(Simulation::Modifiers::WorldBindings& data)
    : Simulation::Modifiers::PlayerEffectAdapter(data) {}

// Linux XP2 RVA 0x2435ef0
AdjustNeutralizeIndefinitely::~AdjustNeutralizeIndefinitely() = default;

// Linux XP2 RVA 0x23a5620
bool AdjustNeutralizeIndefinitely::Initialize(const mod::Definition& definition) {
    m_bNeutralizedIndefinitely = GameEffects::ArgumentProcessor(definition, context).GetBooleanValue("Neutralize", false);
    return true;
}

// Linux XP2 RVA 0x23a5680
bool AdjustNeutralizeIndefinitely::Apply(const Player& object) {
    const auto* player = data_.EditSubject(object);
    auto* upkeep = player ? player->active_upkeep() : nullptr;
    if (m_bNeutralizedIndefinitely) {
        if (!upkeep || !upkeep->governors) return false;
        upkeep->governors->NeutralizeGovernor(nullptr, -1);
        upkeep->governors->ChangeNeutralizedIndefinitely(1);
    }
    return true;
}

// Linux XP2 RVA 0x23a56d0
bool AdjustNeutralizeIndefinitely::Remove(const Player& object) {
    const auto* player = data_.EditSubject(object);
    auto* upkeep = player ? player->active_upkeep() : nullptr;
    if (m_bNeutralizedIndefinitely) {
        if (!upkeep || !upkeep->governors) return false;
        upkeep->governors->ChangeNeutralizedIndefinitely(-1);
    }
    return true;
}

} // namespace GameEffects::Effects
