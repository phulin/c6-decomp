#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAnyoneCondemnsFavor.h"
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
#include "au/GameEffects/Effects/AdjustAnyoneCondemnsFavor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd9a0
const char * AdjustAnyoneCondemnsFavor::GetTypeName() { return "EFFECT_ADJUST_RELIGION_ANYONE_CONDEMNS_FAVOR"; }

// Linux XP2 RVA 0x23cd9b0
void AdjustAnyoneCondemnsFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd9c0
bool AdjustAnyoneCondemnsFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 1).AsInt();
    m_eReligion = static_cast<GameCore::ReligionTypes>(
        args.GetDefinitionIndex("ReligionType", GameCore::Definitions::GetReligionDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cda80
bool AdjustAnyoneCondemnsFavor::Apply(const GameEffects::ModifierObjectReference &, int) {
    if (m_eReligion != GameCore::ReligionTypes::NO_RELIGION &&
        m_eReligion != GameCore::ReligionTypes::RELIGION_PANTHEON) {
        auto * religion = GameCore::Game::Religion::Edit().GetReligion(m_eReligion);
        if (religion) {
            religion->ChangeAnyoneCondemnsFavor(m_iAmount);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23cdac0
bool AdjustAnyoneCondemnsFavor::Remove(const GameEffects::ModifierObjectReference &, int) {
    if (m_eReligion != GameCore::ReligionTypes::NO_RELIGION &&
        m_eReligion != GameCore::ReligionTypes::RELIGION_PANTHEON) {
        auto * religion = GameCore::Game::Religion::Edit().GetReligion(m_eReligion);
        if (religion) {
            religion->ChangeAnyoneCondemnsFavor(static_cast<int>(0u - static_cast<unsigned int>(m_iAmount)));
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>> autoregAdjustAnyoneCondemnsFavor;
}
