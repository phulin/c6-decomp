#include "GameEffects/Effects/AllianceGrantSharedVis.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa050
const char * AllianceGrantSharedVis::GetTypeName() { return "EFFECT_ALLIANCE_GRANT_SHARED_VIS"; }

// Linux XP2 RVA 0x23aa060
void AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa070
bool AllianceGrantSharedVis::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    return true;
}

} // namespace GameEffects::Effects
