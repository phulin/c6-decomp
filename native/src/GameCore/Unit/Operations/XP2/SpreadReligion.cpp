#include "GameCore/Unit/Operations/XP2/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/ReligiousFollowerChangeReason.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE; }

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8550
void SpreadReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc8580
SpreadReligion * SpreadReligion::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpreadReligion.cpp",
        36, 51, 0) SpreadReligion();
}

// Linux XP2 RVA 0x2dc85f0
UnitOperationTypes SpreadReligion::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc8620
SpreadReligion::SpreadReligion() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc8650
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

        GameCore::ReligionTypes eReligion = pkUnit->GetReligion().GetReligionType();
        if (eReligion != static_cast<GameCore::ReligionTypes>(-1)) {
            GameCore::FixedPoint xPressure = ComputePressure(
                pkUnit, pkUnit->GetOwner() != pkCity->GetOwner());
            bool bInitiated = pkCity->GetReligion().HasBeenInitiated(eReligion);

            const auto * const pkUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint>(pkUnit->GetType()));
            if (pkUnitInfo && pkUnit->GetReligion().GetEvictPercent() > 0) {
                pkCity->EditReligion().RemoveOtherReligions(
                    eReligion, pkUnit->GetReligion().GetEvictPercent(), player.GetID());
            }

            pkCity->EditReligion().AddReligiousPressure(
                GameCore::City::FOLLOWER_CHANGE_MISSIONARY, eReligion, xPressure, player.GetID());

            auto text = Localization::Lookup("LOC_KILL_FAITH_PLUS");
            text << xPressure.AsInt();
            if (const auto * const pkReligion =
                    GameCore::Game::Religion::Get().GetReligion(eReligion)) {
                text << pkReligion->GetName().c_str();
            } else {
                text << "";
            }
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u,
                    static_cast<uint>(GameCore::YIELD_FAITH)),
                pkCity->GetComponentID(), pkCity->GetLocation(), text);

            if (pkCity->GetReligion().GetMajorityReligion() == eReligion && !bInitiated) {
                const auto & kYields = GameCore::Definitions::GetYieldDefinitions();
                for (GameCore::Definition::Yield * const & kYield : kYields) {
                    GameCore::YieldTypes eYieldType =
                        static_cast<GameCore::YieldTypes>(kYield->GetCollectionIndex());
                    GameCore::YieldTypes eInitiationYield =
                        pkUnit->GetReligion().GetInitiationYield();
                    const int initiationYieldPopulation =
                        pkUnit->GetReligion().GetInitiationYieldPopulation(eYieldType);
                    const int iPopulation = pkCity->GetPopulation();
                    int iAmount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                        iPopulation * initiationYieldPopulation);
                    if (eYieldType == eInitiationYield) {
                        iAmount += pkUnit->GetReligion().GetInitiationAmount();
                    }
                    if (iAmount > 0) {
                        player.GrantYield(eYieldType, GameCore::FixedPoint(iAmount));

                        Localization::String yieldText;
                        if (eYieldType == GameCore::YIELD_CULTURE) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_CULTURE");
                                yieldText = label;
                            }
                            yieldText << iAmount;
                        } else if (eYieldType == GameCore::YIELD_FAITH) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_FAITH");
                                yieldText = label;
                            }
                            yieldText << iAmount;
                        } else if (eYieldType == GameCore::YIELD_GOLD) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_GOLD");
                                yieldText = label;
                            }
                            yieldText << iAmount;
                        } else if (eYieldType == GameCore::YIELD_SCIENCE) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_SCIENCE");
                                yieldText = label;
                            }
                            yieldText << iAmount;
                        }

                        if (GameCore::Context::Globals::ObserverCanSeePlayer(player.GetID())) {
                            GameCore::Reporting::Event::Send(
                                GameCore::Reporting::Event::Type(0x45b517d6u,
                                    static_cast<uint>(eYieldType)),
                                pkUnit->GetComponentID(), pkUnit->GetLocation(), yieldText);
                        }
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

} // namespace GameCore::Unit::Operations::XP2
