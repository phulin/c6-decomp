#include "GameCore/Unit/Operations/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

#include <algorithm>

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE; }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9d00
SpreadReligion::ClassParameters * SpreadReligion::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2da9d10
const SpreadReligion::ClassParameters * SpreadReligion::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2daccf0
void SpreadReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dacd20
SpreadReligion * SpreadReligion::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.cpp",
        34, 51, 0) SpreadReligion();
}

// Linux XP2 RVA 0x2dacd60
UnitOperationTypes SpreadReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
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
    if (pkUnit->GetReligion().GetSpreadCharges() <= 0) return false;
    if (pkUnit->GetReligion().GetReligionType() == static_cast<GameCore::ReligionTypes>(-1)) return false;

    const auto * pkUnitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (!pkUnitDefinition) return false;
    if (pkUnit->GetDefinition() && GameCore::Context::Globals::GetTags()->HasTag(
            pkUnit->GetDefinition()->GetTypeHash(), "CLASS_INQUISITOR")) return false;

    bool bCanStart = pkUnit->CanMove();
    if (bCanStart && !bIsExclusionTest) {
        auto * pkTarget = GetEligibleTargetCity(pkUnit, pkPlot);
        bCanStart = pkTarget != nullptr;
        if (bCanStart) {
            if (pkResults) {
                int iNumFollowers = 0;
                GameCore::ReligionTypes eMajorityResult = static_cast<GameCore::ReligionTypes>(-1);
                const auto eReligion = pkUnit->GetReligion().GetReligionType();
                const auto xPressure = ComputePressure(pkUnit, pkUnit->GetOwner() != pkTarget->GetOwner());
                pkTarget->EditReligion().SimulateSpreadReligion(
                    eReligion, pkUnit->GetReligion().GetEvictPercent(), xPressure,
                    eMajorityResult, iNumFollowers);

                Localization::String szStringMajority;
                if (eMajorityResult == static_cast<GameCore::ReligionTypes>(-1)) {
                    {
                        const auto noMajorityText = Localization::Lookup(
                            "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_NO_MAJORITY");
                        szStringMajority = noMajorityText;
                    }
                } else {
                    {
                        const auto majorityLabel = Localization::Lookup(
                            "LOC_OPERATION_SIMULATE_SPREAD_RELIGION_MAJORITY");
                        szStringMajority = majorityLabel;
                    }
                    if (const auto * const pkMajorityReligion =
                        GameCore::Game::Religion::Get().GetReligion(eMajorityResult);
                        pkMajorityReligion) {
                        szStringMajority << pkMajorityReligion->GetName().c_str();
                    }
                }

                Localization::String szString = Localization::Lookup(
                    "LOC_OPERATION_SIMULATE_SPREAD_RELIGION");
                szString << iNumFollowers;
                if (const auto * const pkReligion =
                        GameCore::Game::Religion::Get().GetReligion(eReligion)) {
                    szString << pkReligion->GetName().c_str();
                }
                szString << szStringMajority;
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, szString);
            }
        } else if (pkResults) {
            const auto * pkDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
                GameCore::Utilities::MakeHash("DISTRICT_CITY_CENTER"));
            if (pkDistrict) {
                Localization::String text = Localization::Lookup(
                    "LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT");
                text << pkDistrict->GetName();
                GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
    }
    return bCanStart;
}

// Linux XP2 RVA 0x2dad1f0
void SpreadReligion::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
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

        const GameCore::ReligionTypes religion = pkUnit->GetReligion().GetReligionType();
        if (religion != static_cast<GameCore::ReligionTypes>(-1)) {
            const GameCore::FixedPoint pressure = ComputePressure(
                pkUnit, pkUnit->GetOwner() != pkCity->GetOwner());
            const bool initiated = pkCity->GetReligion().HasBeenInitiated(religion);

            const auto * unitDefinition = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint>(pkUnit->GetType()));
            if (unitDefinition && pkUnit->GetReligion().GetEvictPercent() > 0) {
                pkCity->EditReligion().RemoveOtherReligions(
                    religion, pkUnit->GetReligion().GetEvictPercent(), player.GetID());
            }

            pkCity->EditReligion().AddReligiousPressure(
                GameCore::City::FOLLOWER_CHANGE_MISSIONARY, religion, pressure, player.GetID());

            auto text = Localization::Lookup("LOC_KILL_FAITH_PLUS");
            text << pressure.AsInt();
            if (const auto * const religionData = GameCore::Game::Religion::Get().GetReligion(religion)) {
                text << religionData->GetName().c_str();
            }
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u,
                    static_cast<uint>(GameCore::YIELD_FAITH)),
                pkCity->GetComponentID(), pkCity->GetLocation(), text);

            if (pkCity->GetReligion().GetMajorityReligion() == religion && !initiated) {
                const auto yield = pkUnit->GetReligion().GetInitiationYield();
                if (yield != static_cast<GameCore::YieldTypes>(-1)) {
                    const int amount = pkUnit->GetReligion().GetInitiationAmount();
                    player.GrantYield(yield, GameCore::FixedPoint(amount));

                    Localization::String yieldText;
                    if (yield == GameCore::YIELD_CULTURE) {
                        {
                            const auto label = Localization::Lookup("LOC_KILL_CULTURE");
                            yieldText = label;
                        }
                        yieldText << amount;
                    } else if (yield == GameCore::YIELD_FAITH) {
                        {
                            const auto label = Localization::Lookup("LOC_KILL_FAITH");
                            yieldText = label;
                        }
                        yieldText << amount;
                    } else if (yield == GameCore::YIELD_GOLD) {
                        {
                            const auto label = Localization::Lookup("LOC_KILL_GOLD");
                            yieldText = label;
                        }
                        yieldText << amount;
                    } else if (yield == GameCore::YIELD_SCIENCE) {
                        {
                            const auto label = Localization::Lookup("LOC_KILL_SCIENCE");
                            yieldText = label;
                        }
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
        if (pkUnit->GetReligion().GetSpreadCharges() > 0) {
            pkUnit->FinishMoves();
        } else {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
            player.EditUnits().DelayedDestroy(pkUnit);
        }
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dad800
GameCore::City::Instance * SpreadReligion::GetEligibleTargetCity(
    const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    if (!pkPlot) return nullptr;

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
        auto * pkMap = GameCore::Context::Globals::GetMap();
        const auto * pAdjacentPlot = pkMap->GetAdjacentPlot(
            pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
        if (pAdjacentPlot) {
            if (pAdjacentPlot->GetCityAttributes().IsCity()) {
                auto * pkCity = GameCore::City::CManager::EditCityAt(pAdjacentPlot->GetLocation());
                if (pkCity) {
                    if (!pkUnit->GetReligion().IsNoForeignSpread() ||
                        pkCity->GetOwner() == pkUnit->GetOwner()) return pkCity;
                }
            }
        }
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

} // namespace GameCore::Unit::Operations
