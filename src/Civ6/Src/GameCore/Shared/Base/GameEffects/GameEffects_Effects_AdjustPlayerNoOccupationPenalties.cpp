#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerNoOccupationPenalties.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerNoOccupationPenalties.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f500
const char * AdjustPlayerNoOccupationPenalties::GetTypeName() { return "EFFECT_ADJUST_PLAYER_NO_OCCUPATION_PENALTIES"; }

// Linux XP2 RVA 0x234f510
void AdjustPlayerNoOccupationPenalties::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f520
bool AdjustPlayerNoOccupationPenalties::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bNoPenalties = args.GetBooleanValue("NoPenalties", true);
    return true;
}

// Linux XP2 RVA 0x234f590
bool AdjustPlayerNoOccupationPenalties::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetNoOccupationPenalties(m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x234f5b0
bool AdjustPlayerNoOccupationPenalties::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetNoOccupationPenalties(!m_bNoPenalties);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>> autoregAdjustPlayerNoOccupationPenalties;
}
