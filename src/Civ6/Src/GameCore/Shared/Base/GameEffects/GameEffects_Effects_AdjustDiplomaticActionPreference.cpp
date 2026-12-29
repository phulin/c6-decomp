#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDiplomaticActionPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDiplomaticActionPreference>> autoregAdjustDiplomaticActionPreference;
}
