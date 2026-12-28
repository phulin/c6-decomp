#include "Types/Vector.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDiplomaticActionPreference.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDiplomaticActionPreference.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349e90
const char * AdjustDiplomaticActionPreference::GetTypeName() { return "EFFECT_ADJUST_DIPLOMATIC_ACTION_PREFERENCE"; }

// Linux XP2 RVA 0x2349ea0
void AdjustDiplomaticActionPreference::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349eb0
bool AdjustDiplomaticActionPreference::Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> indices;
    const auto end = args.GetDefinitionIndices("Action", GameCore::Definitions::GetDiplomaticActionDefinitions(), indices);
    m_actions.clear();
    m_actions.reserve(indices.size());
    for (auto it = indices.begin(); end != it; ++it)
        m_actions.push_back(static_cast<GameCore::AI::DiplomaticActions>(*it));
    m_favored = args.GetBooleanValue("Favored", false);
    m_owner = parameters.Owner->QueryInterface<IPlayerInterface>()->EditPlayer();
    return true;
}

// Linux XP2 RVA 0x2349fc0
bool AdjustDiplomaticActionPreference::Apply(GameEffects::PlayerReference player) {
    auto action = m_actions.begin();
    const auto end = m_actions.end();
    for (; action != end; ++action) {
        if (*action == GameCore::AI::DiplomaticActions::NO_DIPLOMATIC_ACTION)
            continue;
        if (m_favored) {
            m_owner->GetDiplomaticAI().SetPartnerActionPreference(
                player->GetID(), *action, GameCore::AI::DiplomaticPreference::FAVORED);
        } else {
            m_owner->GetDiplomaticAI().SetPartnerActionPreference(
                player->GetID(), *action, GameCore::AI::DiplomaticPreference::DISFAVORED);
        }
    }
    return true;
}

// Linux XP2 RVA 0x234a050
bool AdjustDiplomaticActionPreference::Remove(GameEffects::PlayerReference player) {
    auto action = m_actions.begin();
    const auto end = m_actions.end();
    for (; action != end; ++action) {
        if (*action == GameCore::AI::DiplomaticActions::NO_DIPLOMATIC_ACTION)
            continue;
        m_owner->GetDiplomaticAI().SetPartnerActionPreference(
            player->GetID(), *action, GameCore::AI::DiplomaticPreference::NEUTRAL);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDiplomaticActionPreference.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>> autoregAdjustDiplomaticActionPreference;
}
