#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGovernorUseFavor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0f80
const char * AdjustGovernorUseFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR"; }

// Linux XP2 RVA 0x23d0f90
void AdjustGovernorUseFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustGovernorUseFavor");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Game Effect for granting Favor through promoting the specified governor type OR neutralizing all governors of the specified type");
    info.Argument("GovernorType")
        .Description("A text value indicating the Governor type that grants favor when promoted.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .DefaultValue("NO_GOVERNOR");
    info.Argument("Neutralize")
        .Description("A boolean value determining if the Governor type should be neutralized.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("FavorAmount")
        .Description("An integer value indicating the amount of favor gained when the specified governor is promoted")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23d1070
bool AdjustGovernorUseFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_GovernorType = static_cast<GameCore::GovernorTypes>(args.GetDefinitionIndex(
        "GovernorType", GameCore::Definitions::GetGovernorDefinitions(), 0xffffffffu));
    m_bNeutralize = args.GetBooleanValue("Neutralize", false);
    m_iFavorAmount = args.GetNumericValue("FavorAmount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d1160
bool AdjustGovernorUseFavor::Apply(GameEffects::PlayerReference object) {
    if (m_GovernorType == GameCore::GovernorTypes::NO_GOVERNOR) return true;

    auto & governors = GameCore::Player::Governors::Edit(object->GetID());
    governors.SetTargetGovernor(m_GovernorType);
    if (m_bNeutralize) {
        if (governors.HasGovernor(m_GovernorType)) {
            auto * governor = governors.EditGovernor(m_GovernorType);
            if (governor) {
                const auto * parameters = GameCore::Context::Globals::GetParameters();
                governors.NeutralizeGovernor(
                    governor, parameters->ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS());
            }
        }
    } else {
        governors.ChangeDiplomaticFavor(m_iFavorAmount);
        GameCore::Reporting::Event::Send(0x68e7d3dau,
                                         static_cast<int>(object->GetID()), m_iFavorAmount, 4);
    }
    return true;
}

// Linux XP2 RVA 0x23d1220
bool AdjustGovernorUseFavor::Remove(GameEffects::PlayerReference object) {
    auto & governors = GameCore::Player::Governors::Edit(object->GetID());
    if (m_GovernorType != GameCore::GovernorTypes::NO_GOVERNOR) {
        governors.SetTargetGovernor(GameCore::GovernorTypes::NO_GOVERNOR);
        governors.ChangeDiplomaticFavor(
            static_cast<int>(0u - static_cast<unsigned int>(m_iFavorAmount)));
        GameCore::Reporting::Event::Send(0x68e7d3dau,
                                         static_cast<int>(object->GetID()),
                                         static_cast<int>(0u - static_cast<unsigned int>(m_iFavorAmount)), 4);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorUseFavor>> autoregAdjustGovernorUseFavor;
}
