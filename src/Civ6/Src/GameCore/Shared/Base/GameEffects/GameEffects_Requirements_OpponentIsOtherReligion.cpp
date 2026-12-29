#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_OpponentIsOtherReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameEffects/Requirements/OpponentIsOtherReligion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b520
const char * OpponentIsOtherReligion::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION";
}

// Linux XP2 RVA 0x237b530
void OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b6a0
bool OpponentIsOtherReligion::ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) {
    const auto& first = GameCore::Context::Globals::GetPlayer(ePlayer1);
    const auto& second = GameCore::Context::Globals::GetPlayer(ePlayer2);
    auto a = first.GetReligion().GetReligionTypeCreated();
    if (a == GameCore::ReligionTypes::NO_RELIGION)
        a = first.GetReligion().GetReligionInMajorityOfCities();
    auto b = second.GetReligion().GetReligionTypeCreated();
    if (b == GameCore::ReligionTypes::NO_RELIGION)
        b = second.GetReligion().GetReligionInMajorityOfCities();
    return a != GameCore::ReligionTypes::NO_RELIGION && b != GameCore::ReligionTypes::NO_RELIGION && a != b;
}

// Linux XP2 RVA 0x237b540
bool OpponentIsOtherReligion::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    auto state = GameEffects::RequirementState::NotMet;
    const auto * owner = GetContext()->QueryInterface<GameEffects::IPlayerInterface>();
    const auto * subject = GetSubject()->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (owner && subject) {
        const auto * player = owner->GetPlayer();
        const auto * combat = subject->GetCombat();
        if (combat->PlayerIsAttacking(player->GetID())) {
            if (combat->DefendingDistrict &&
                ArePlayersFollowingDifferentReligions(player->GetID(), combat->DefendingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            } else if (combat->DefendingUnit &&
                       ArePlayersFollowingDifferentReligions(player->GetID(), combat->DefendingUnit->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            }
        } else {
            if (combat->AttackingDistrict &&
                ArePlayersFollowingDifferentReligions(player->GetID(), combat->AttackingDistrict->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            } else if (combat->AttackingUnit &&
                       ArePlayersFollowingDifferentReligions(player->GetID(), combat->AttackingUnit->GetOwner())) {
                state = GameEffects::RequirementState::Met;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::OpponentIsOtherReligion>> autoregOpponentIsOtherReligion;
}
