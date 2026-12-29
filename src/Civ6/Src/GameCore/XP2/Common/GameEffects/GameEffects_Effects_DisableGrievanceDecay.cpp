#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_DisableGrievanceDecay.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DisableGrievanceDecay.cpp.h"

// Linux XP2 RVA 0x23dc810
bool GameEffects::Effects::DisableGrievanceDecay::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc710
const char * DisableGrievanceDecay::GetTypeName() { return "EFFECT_DISABLE_PLAYER_GRIEVANCE_DECAY"; }

// Linux XP2 RVA 0x23dc720
void DisableGrievanceDecay::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Disable")
        .ArgumentType("bool")
        .IsRequired();
}

// Linux XP2 RVA 0x23dc750
bool DisableGrievanceDecay::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Disable = args.GetBooleanValue("Disable", true);
    return true;
}

// Linux XP2 RVA 0x23dc7c0
bool DisableGrievanceDecay::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetGrievanceDecayDisabled(m_Disable);
    return true;
}

// Linux XP2 RVA 0x23dc7e0
bool DisableGrievanceDecay::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetGrievanceDecayDisabled(!m_Disable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DisableGrievanceDecay>> autoregDisableGrievanceDecay;
}
