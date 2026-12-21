#include "GameEffects/Requirements/PlayerWallThreshold.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c3830
void PlayerWallThreshold::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c4240
// Linux XP2 RVA 0x23c4330
PlayerWallThreshold::~PlayerWallThreshold() {
    m_OnCityBuilt.Unsubscribe();
    m_OnCityDestroyed.Unsubscribe();
    m_OnBuildingConstructed.Unsubscribe();
    m_OnBuildingDestroyed.Unsubscribe();
    m_OnBuildingPillageChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23c3820
const char* PlayerWallThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_AVERAGE_WALL_LEVEL_THRESHOLD";
}

// Linux XP2 RVA 0x23c45d0
void PlayerWallThreshold::OnCityBuilt(GameCore::City::Instance * city) {
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c4620
void PlayerWallThreshold::OnCityDestroyed(const GameCore::City::Instance * city) {
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c4670
void PlayerWallThreshold::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes,
    int,
    bool) {
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c46c0
void PlayerWallThreshold::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes,
    int,
    bool) {
    const auto* subject = SimpleRequirement::GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c4710
void PlayerWallThreshold::OnBuildingPillageChanged(
    const GameCore::City::Instance * city,
    GameCore::BuildingTypes,
    bool) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements
