#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerWallThreshold.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerWallThreshold.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c3840
bool PlayerWallThreshold::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_fAverageWallLevelThreshold = arguments.GetNumericValue(
        "AverageWallLevelThreshold", FixedPointT<8>(0)).AsFloat();
    m_bAboveThreshold = arguments.GetBooleanValue("AboveThreshold", true);

    std::weak_ptr<PlayerWallThreshold> weak1 =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x24167d0
    auto listener1 = [weak1](GameCore::City::Instance * city, bool) {
        if (auto self = weak1.lock()) self->OnCityBuilt(city);
    };
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerWallThreshold>> autoregPlayerWallThreshold;
}
