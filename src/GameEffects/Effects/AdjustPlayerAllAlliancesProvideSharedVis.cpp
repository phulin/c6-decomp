#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerAllAlliancesProvideSharedVis.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerAllAlliancesProvideSharedVis.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a59a0
const char * AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALL_ALLIANCES_PROVIDE_SHARED_VIS"; }

// Linux XP2 RVA 0x23a59b0
void AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a59c0
bool AdjustPlayerAllAlliancesProvideSharedVis::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bNoPenalties = args.GetBooleanValue("ShareVis", false);
    return true;
}

// Linux XP2 RVA 0x23a5a20
bool AdjustPlayerAllAlliancesProvideSharedVis::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetAlliancesProvideSharedVis(m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x23a5a40
bool AdjustPlayerAllAlliancesProvideSharedVis::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetAlliancesProvideSharedVis(!m_bNoPenalties);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAllAlliancesProvideSharedVis.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>> autoregAdjustPlayerAllAlliancesProvideSharedVis;
}
