#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCondemnProhibited.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCondemnProhibited.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCondemnProhibited>> autoregAdjustCondemnProhibited;
}
