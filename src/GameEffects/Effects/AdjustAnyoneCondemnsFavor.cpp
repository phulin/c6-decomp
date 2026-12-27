#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustAnyoneCondemnsFavor.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAnyoneCondemnsFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneCondemnsFavor>> autoregAdjustAnyoneCondemnsFavor;
}
