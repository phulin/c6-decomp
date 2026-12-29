#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerAlliancesSharedVis.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis>> autoregAdjustPlayerAllAlliancesProvideSharedVis;
}
