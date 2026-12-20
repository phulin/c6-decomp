#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/AdjustDiplomaticActionPreference.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349e90
const char* AdjustDiplomaticActionPreference::GetTypeName() { return "EFFECT_ADJUST_DIPLOMATIC_ACTION_PREFERENCE"; }

// Linux XP2 RVA 0x2349ea0
void AdjustDiplomaticActionPreference::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2349eb0
bool AdjustDiplomaticActionPreference::Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    ArgumentProcessor::ArgumentIndexList indices;
    const auto end = args.GetDefinitionIndices("Action", GameCore::Definitions::GetDiplomaticActionDefinitions(), indices);
    m_actions.clear();
    m_actions.reserve(indices.size());
    for (auto it = indices.begin(); it != end; ++it)
        m_actions.push_back(static_cast<GameCore::AI::DiplomaticActions>(*it));
    m_favored = args.GetBooleanValue("Favored", false);
    auto* owner = parameters.Owner ? parameters.Owner->QueryInterface<IPlayerInterface>() : nullptr;
    m_owner = owner ? owner->EditPlayer() : nullptr;
    return m_owner != nullptr;
}

// Linux XP2 RVA 0x2349fc0
bool AdjustDiplomaticActionPreference::Apply(PlayerReference player) {
    using namespace GameCore::AI;
    for (auto action : m_actions) {
        if (action == DiplomaticActions{-1}) continue;
        m_owner->GetDiplomaticAI().SetPartnerActionPreference(GameCore::PlayerTypes(player->GetID()), action,
            m_favored ? DiplomaticPreference::FAVORED : DiplomaticPreference::DISFAVORED);
    }
    return true;
}

// Linux XP2 RVA 0x234a050
bool AdjustDiplomaticActionPreference::Remove(PlayerReference player) {
    using namespace GameCore::AI;
    for (auto action : m_actions) {
        if (action == DiplomaticActions{-1}) continue;
        m_owner->GetDiplomaticAI().SetPartnerActionPreference(GameCore::PlayerTypes(player->GetID()), action,
            DiplomaticPreference::NEUTRAL);
    }
    return true;
}

// Linux XP2 RVA 0x24808b0
AdjustDiplomaticActionPreference::AdjustDiplomaticActionPreference() = default;

} // namespace GameEffects::Effects
