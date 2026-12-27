#include "GameEffects/Requirements/AllianceNotCombatTargetReligion.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/AllianceNotCombatTargetReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b48f0
const char * AllianceNotCombatTargetReligion::GetTypeName() {
    return "REQUIREMENT_COMBAT_ENEMY_NOT_ALLIANCE_RELIGION";
}

// Linux XP2 RVA 0x23b4900
void AllianceNotCombatTargetReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b4910
bool AllianceNotCombatTargetReligion::OnInitialize(const RequirementParameters&) {
    auto state = RequirementState::NeverMet;
    if (const auto* alliance = GetContext()->QueryInterface<IAllianceInterface>()) {
        const auto  c6b35 = alliance->GetAlliance(); auto& first = std::get<0>(c6b35); (void)first; auto& second = std::get<1>(c6b35); (void)second; auto& type = std::get<2>(c6b35); (void)type;
        auto* subject = GetSubject()->QueryInterface<IProposedCombatInterface>();
        const auto& players = GameCore::Context::Globals::GetPlayerManager();
        if (subject) {
            const auto* combat = subject->EditCombat();
            if (combat->CombatType == GameCore::CombatTypes::COMBAT_RELIGIOUS && combat->AttackingUnit) {
                const auto attacker = combat->AttackingUnit->GetOwner();
                const auto* target = combat->AttackingUnit;
                if (attacker == first || attacker == second) {
                    target = combat->DefendingUnit;
                    if (target) {
                        const auto defender = target->GetOwner();
                        target = defender == first || defender == second ? nullptr : combat->DefendingUnit;
                    }
                }
                if (target) {
                    const auto religion = target->GetReligion().GetReligionType();
                    const auto* a = players.GetValidPlayer(first);
                    const auto* b = players.GetValidPlayer(second);
                    if (a && b) {
                        const auto& firstReligion = a->GetReligion();
                        const auto& secondReligion = b->GetReligion();
                        const auto firstType = firstReligion.GetReligionTypeCreated();
                        const auto secondType = secondReligion.GetReligionTypeCreated();
                        if (religion != firstType && religion != secondType) state = RequirementState::Met;
                    }
                }
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/AllianceNotCombatTargetReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceNotCombatTargetReligion>> autoregAllianceNotCombatTargetReligion;
}
