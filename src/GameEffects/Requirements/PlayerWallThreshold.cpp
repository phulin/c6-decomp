#include "GameEffects/Requirements/PlayerWallThreshold.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "au/GameEffects/Requirements/PlayerWallThreshold.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c3840
bool PlayerWallThreshold::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_fAverageWallLevelThreshold = arguments.GetNumericValue(
        "AverageWallLevelThreshold", FixedPointT<8>(0)).AsFloat();
    m_bAboveThreshold = arguments.GetBooleanValue("AboveThreshold", true);

    auto & signals = parameters.GameEffects.GetSignals();
    std::weak_ptr<PlayerWallThreshold> weak1 =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x24167d0
    auto listener1 = [weak1](GameCore::City::Instance * city, bool) {
        if (auto self = weak1.lock()) self->OnCityBuilt(city);
    };
    m_OnCityBuilt = signals.OnCityBuilt.Subscribe(listener1);

    std::weak_ptr<PlayerWallThreshold> weak2 =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x2416970
    auto listener2 = [weak2](const GameCore::City::Instance * city) {
        if (auto self = weak2.lock()) if (city) self->OnCityDestroyed(city);
    };
    m_OnCityDestroyed = signals.OnCityDestroyed.Subscribe(listener2);

    std::weak_ptr<PlayerWallThreshold> weak3 =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x2416b10
    auto listener3 = [weak3](const GameCore::City::Instance * city,
                             GameCore::BuildingTypes building,
                             int count,
                             bool original) {
        if (auto self = weak3.lock()) if (city)
            self->OnBuildingConstructed(city, building, count, original);
    };
    m_OnBuildingConstructed = signals.OnBuildingConstructed.Subscribe(listener3);

    std::weak_ptr<PlayerWallThreshold> weak4 =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x2416cb0
    auto listener4 = [weak4](const GameCore::City::Instance * city,
                             GameCore::BuildingTypes building,
                             int count,
                             bool original) {
        if (auto self = weak4.lock()) if (city)
            self->OnBuildingDestroyed(city, building, count, original);
    };
    m_OnBuildingDestroyed = signals.OnBuildingDestroyed.Subscribe(listener4);

    std::weak_ptr<PlayerWallThreshold> weak5 =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x2416e50
    auto listener5 = [weak5](const GameCore::City::Instance * city,
                             GameCore::BuildingTypes building,
                             bool pillage) {
        if (auto self = weak5.lock()) if (city)
            self->OnBuildingPillageChanged(city, building, pillage);
    };
    m_OnBuildingPillageChanged = signals.OnBuildingPillageChanged.Subscribe(listener5);
    return true;
}

// Linux XP2 RVA 0x23c4350
GameEffects::RequirementState PlayerWallThreshold::Test() {
    const auto * playerOwner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto * playerOpponent = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    int iLevelsOwnerCanBuild = 0;
    int iPossibleWallLevels = 0;
    const int iOpponentCities = playerOpponent->GetCities().GetCount();
    int iOpponentWallLevels = 0;

    const auto & kBuildingTypes = GameCore::Definitions::GetBuildingDefinitions();
    for (const auto & pBuildingDef : kBuildingTypes) {
        if (!pBuildingDef->GetOuterDefenseHitPoints().IsValid() ||
            pBuildingDef->GetOuterDefenseHitPoints().Get() <= 0)
            continue;

        bool bHasTechAndCivic = true;
        if (pBuildingDef->GetPrereqCivicReference()) {
            const auto & culture = playerOwner->GetCulture();
            const auto * civic = pBuildingDef->GetPrereqCivicReference();
            bHasTechAndCivic = culture.HasCivic(
                static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex()));
        }
        if (bHasTechAndCivic && pBuildingDef->GetPrereqTechReference()) {
            const auto & techs = playerOwner->GetTechs();
            const auto * technology = pBuildingDef->GetPrereqTechReference();
            bHasTechAndCivic = techs.HasTech(
                static_cast<GameCore::TechTypes>(technology->GetCollectionIndex()));
        }

        const GameCore::BuildingTypes eBuilding =
            static_cast<GameCore::BuildingTypes>(pBuildingDef->GetCollectionIndex());
        for (const auto & kCity : playerOpponent->GetCities())
            if (kCity.GetBuildings().HasBuilding(eBuilding)) ++iOpponentWallLevels;

        ++iPossibleWallLevels;
        iLevelsOwnerCanBuild += bHasTechAndCivic;
    }

    if (iOpponentCities <= 0) return GameEffects::RequirementState::NotMet;
    if (iPossibleWallLevels <= 0) return GameEffects::RequirementState::NotMet;
    if (iLevelsOwnerCanBuild <= 0) return GameEffects::RequirementState::NotMet;
    if (m_bAboveThreshold) {
        const float level = static_cast<float>(iPossibleWallLevels * iOpponentWallLevels) /
            static_cast<float>(iLevelsOwnerCanBuild * iOpponentCities);
        if (level > m_fAverageWallLevelThreshold)
            return GameEffects::RequirementState::Met;
    } else {
        const float level = static_cast<float>(iPossibleWallLevels * iOpponentWallLevels) /
            static_cast<float>(iLevelsOwnerCanBuild * iOpponentCities);
        if (level < m_fAverageWallLevelThreshold) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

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
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c4620
void PlayerWallThreshold::OnCityDestroyed(const GameCore::City::Instance * city) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c4670
void PlayerWallThreshold::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes,
    int,
    bool) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c46c0
void PlayerWallThreshold::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes,
    int,
    bool) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerWallThreshold.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWallThreshold>> autoregPlayerWallThreshold;
}
