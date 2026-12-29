#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

#include <algorithm>

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE; }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daccf0
void SpreadReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dacd90
SpreadReligion::SpreadReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dadaa0
Request SpreadReligion::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2dacdc0
bool SpreadReligion::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0 || pkUnit->GetReligion().GetReligionType() == static_cast<GameCore::ReligionTypes>(-1)) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (!pkUnitDefinition) return false;
    if (pkUnit->GetDefinition() && GameCore::Context::Globals::GetTags()->HasTag(
            pkUnit->GetDefinition()->GetTypeHash(), "CLASS_INQUISITOR")) return false;

    int bCanStart = pkUnit->CanMove();
    if (!bCanStart) return bCanStart;
    if (bIsExclusionTest) return bCanStart;

    auto * pkTarget = GetEligibleTargetCity(pkUnit, pkPlot);
    if (!pkTarget) {
        if (pkResults) {
            const auto & kDistrictDefinitions = GameCore::Definitions::GetDistrictDefinitions();
            const auto * pkDistrict = kDistrictDefinitions.Find(
                GameCore::Utilities::MakeHash("DISTRICT_CITY_CENTER"));
            if (pkDistrict) {
                Localization::String text = Localization::Lookup(
                    "LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT");
                text << pkDistrict->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
        return false;
    }
    if (pkResults) {
        int iNumFollowers = 0;
        GameCore::ReligionTypes eMajorityResult = static_cast<GameCore::ReligionTypes>(-1);

        GameCore::ReligionTypes eReligion = pkUnit->GetReligion().GetReligionType();
        GameCore::FixedPoint xPressure = ComputePressure(
            pkUnit, pkUnit->GetOwner() != pkTarget->GetOwner());
        pkTarget->EditReligion().SimulateSpreadReligion(
            eReligion, pkUnit->GetReligion().GetEvictPercent(), xPressure,
            eMajorityResult, iNumFollowers);
        Localization::String szStringMajority;
        if (eMajorityResult == static_cast<GameCore::ReligionTypes>(-1)) {
            {
                szStringMajority = Localization::Lookup(
                    "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_NO_MAJORITY");
            }
        } else {
            {
                szStringMajority = Localization::Lookup(
                    "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_MAJORITY");
            }
            if (const auto * const pkMajorityReligion =
                GameCore::Game::Religion::Get().GetReligion(eMajorityResult)) {
                szStringMajority << pkMajorityReligion->GetName().c_str();
            }
        }
        Localization::String szString = Localization::Lookup(
            "LOC_OPERATION_SIMULATE_SPREAD_RELIGION");
        szString << iNumFollowers;
        const auto * const pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
        if (pkReligion) {
            szString << pkReligion->GetName().c_str();
        }
        szString << szStringMajority;
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
    }
    return true;
}

// Linux XP2 RVA 0x2dad1f0
void SpreadReligion::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto * pkCity = GetEligibleTargetCity(pkUnit, pkUnit->GetPlot());
    if (pkCity) {
        const bool visible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
        if (visible) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x981a9186u, 0xcfeda39au), pkUnit->GetComponentID());
        }

        GameCore::ReligionTypes eReligion = pkUnit->GetReligion().GetReligionType();
        if (eReligion != static_cast<GameCore::ReligionTypes>(-1)) {
            GameCore::FixedPoint xPressure = ComputePressure(
                pkUnit, pkUnit->GetOwner() != pkCity->GetOwner());
            bool bInitiated = pkCity->GetReligion().HasBeenInitiated(eReligion);
            const auto * unitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint>(pkUnit->GetType()));
            if (unitDefinition && pkUnit->GetReligion().GetEvictPercent() > 0) {
                pkCity->EditReligion().RemoveOtherReligions(
                    eReligion, pkUnit->GetReligion().GetEvictPercent(), player.GetID());
            }

            pkCity->EditReligion().AddReligiousPressure(
                GameCore::City::FOLLOWER_CHANGE_MISSIONARY, eReligion, xPressure, player.GetID());

            auto text = Localization::Lookup("LOC_KILL_FAITH_PLUS");
            text << xPressure.AsInt();
            const auto * const pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
            if (pkReligion) {
                text << pkReligion->GetName().c_str();
            }
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u,
                    static_cast<uint>(GameCore::YIELD_FAITH)),
                pkCity->GetComponentID(), pkCity->GetLocation(), text);

            if (pkCity->GetReligion().GetMajorityReligion() == eReligion && !bInitiated) {
                const auto yield = pkUnit->GetReligion().GetInitiationYield();
                if (yield != static_cast<GameCore::YieldTypes>(-1)) {
                    const int amount = pkUnit->GetReligion().GetInitiationAmount();
                    player.GrantYield(yield, amount);

                    Localization::String yieldText;
                    if (yield == GameCore::YIELD_CULTURE) {
                        yieldText = Localization::Lookup("LOC_KILL_CULTURE");
                        yieldText << amount;
                    } else if (yield == GameCore::YIELD_FAITH) {
                        yieldText = Localization::Lookup("LOC_KILL_FAITH");
                        yieldText << amount;
                    } else if (yield == GameCore::YIELD_GOLD) {
                        yieldText = Localization::Lookup("LOC_KILL_GOLD");
                        yieldText << amount;
                    } else if (yield == GameCore::YIELD_SCIENCE) {
                        yieldText = Localization::Lookup("LOC_KILL_SCIENCE");
                        yieldText << amount;
                    }

                    if (GameCore::Context::Globals::ObserverCanSeePlayer(player.GetID())) {
                        GameCore::Reporting::Event::Send(
                            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<uint>(yield)),
                            pkUnit->GetComponentID(), pkUnit->GetLocation(), yieldText);
                    }
                }
            }
        }

        pkUnit->EditReligion().ChangeSpreadCharges(-1);
        if (pkUnit->GetReligion().GetSpreadCharges() <= 0) {
            GameCore::Reporting::Event::Send(
                0xc1300ee7u, pkUnit->GetComponentID(), 0);
            player.EditUnits().DelayedDestroy(pkUnit);
        } else {
            pkUnit->FinishMoves();
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dad800
GameCore::City::Instance * SpreadReligion::GetEligibleTargetCity(
    const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    if (pkPlot) {
        if (pkPlot->GetCityAttributes().IsCity()) {
            if (pkPlot->GetOwner() == pkUnit->GetOwner()) {
                auto * pkCity = GameCore::City::CManager::EditCityAt(pkPlot->GetLocation());
                if (pkCity) {
                    if (!pkUnit->GetReligion().IsNoForeignSpread() ||
                        pkCity->GetOwner() == pkUnit->GetOwner()) return pkCity;
                }
            }
        }

        for (int iI = 0; iI < 6; ++iI) {
            const auto * pAdjacentPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
                pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
            if (pAdjacentPlot) {
                if (pAdjacentPlot->GetCityAttributes().IsCity()) {
                    if (GameCore::City::CManager::EditCityAt(pAdjacentPlot->GetLocation())) {
                        if (!pkUnit->GetReligion().IsNoForeignSpread() ||
                            GameCore::City::CManager::EditCityAt(pAdjacentPlot->GetLocation())->GetOwner() == pkUnit->GetOwner()) return GameCore::City::CManager::EditCityAt(pAdjacentPlot->GetLocation());
                    }
                }
            }
        }
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dad960
GameCore::FixedPoint SpreadReligion::ComputePressure(
    const GameCore::Unit::Instance * pkUnit, bool bForeignCity) const {
    GameCore::FixedPoint pressure(pkUnit->GetReligion().GetReligiousStrength());
    pressure = (pressure * GameCore::FixedPoint(
        GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_STRENGTH_MULTIPLIER())) /
        GameCore::FixedPoint(100);
    pressure = std::max(0, pressure.AsInt() - pkUnit->GetDamage());

    if (pkUnit->GetReligion().GetForeignSpreadModifier() > 0 && bForeignCity) {
        pressure = (pressure * GameCore::FixedPoint(
            100 + pkUnit->GetReligion().GetForeignSpreadModifier())) / GameCore::FixedPoint(100);
    }
    return pressure;
}

// Linux XP2 RVA 0x2dacd20
SpreadReligion * SpreadReligion::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_SpreadReligion.cpp"),
        34, 51, 0) SpreadReligion();
}

// Linux XP2 RVA 0x2dacd60
UnitOperationTypes SpreadReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

} // namespace GameCore::Unit::Operations
