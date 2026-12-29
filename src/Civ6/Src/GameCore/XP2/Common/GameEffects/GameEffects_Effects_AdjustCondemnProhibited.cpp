#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCondemnProhibited.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCondemnProhibited.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfa80
const char * AdjustCondemnProhibited::GetTypeName() { return "EFFECT_ADJUST_RELIGION_CONDEMN_PROHIBITED"; }

// Linux XP2 RVA 0x23cfa90
void AdjustCondemnProhibited::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cfaa0
bool AdjustCondemnProhibited::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Prohibited = args.GetNumericValue("Prohibited", 1).AsInt() != 0;
    m_eReligion = static_cast<GameCore::ReligionTypes>(
        args.GetDefinitionIndex("ReligionType", GameCore::Definitions::GetReligionDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfb60
bool AdjustCondemnProhibited::Apply(const GameEffects::ModifierObjectReference &, int) {
    if (m_eReligion == GameCore::ReligionTypes::NO_RELIGION
        || m_eReligion == GameCore::ReligionTypes::RELIGION_PANTHEON) return false;
    GameCore::Game::Religion * gameReligion = &GameCore::Game::Religion::Edit();
    GameCore::Game::ReligionData * religionData = gameReligion->GetReligion(m_eReligion);
    if (religionData == nullptr) return false;
    religionData->SetCondemnProhibited(m_Prohibited);
    return true;
}

// Linux XP2 RVA 0x23cfba0
bool AdjustCondemnProhibited::Remove(const GameEffects::ModifierObjectReference &, int) {
    if (m_eReligion == GameCore::ReligionTypes::NO_RELIGION
        || m_eReligion == GameCore::ReligionTypes::RELIGION_PANTHEON) return false;
    GameCore::Game::Religion * gameReligion = &GameCore::Game::Religion::Edit();
    GameCore::Game::ReligionData * religionData = gameReligion->GetReligion(m_eReligion);
    if (religionData == nullptr) return false;
    religionData->SetCondemnProhibited(!m_Prohibited);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>> autoregAdjustCondemnProhibited;
}
