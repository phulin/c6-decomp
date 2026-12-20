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
    for (auto it = indices.begin(); it != end; ++it)
        m_actions.push_back(static_cast<GameCore::AI::DiplomaticActions>(*it));
    m_favored = args.GetBooleanValue("Favored", false);
    auto* owner = parameters.Owner ? parameters.Owner->QueryInterface<IPlayerInterface>() : nullptr;
    m_owner = owner ? owner->EditPlayer() : nullptr;
    return m_owner != nullptr;
}

} // namespace GameEffects::Effects
