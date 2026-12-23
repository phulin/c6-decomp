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
            if (const auto * religionData = GameCore::Game::Religion::Get().GetReligion(religion)) {
                text << religionData->GetName().c_str();
            } else {
                text << "";
            }
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u,
                    static_cast<uint>(GameCore::YIELD_FAITH)),
                pkCity->GetComponentID(), pkCity->GetLocation(), text);

            if (pkCity->GetReligion().GetMajorityReligion() == religion && !initiated) {
                const auto & yields = GameCore::Definitions::GetYieldDefinitions();
                auto it = yields.begin();
                const auto end = yields.end();
                while (it != end) {
                    const auto yield = static_cast<GameCore::YieldTypes>((*it)->GetCollectionIndex());
                    const auto initiationYield = pkUnit->GetReligion().GetInitiationYield();
                    const int initiationYieldPopulation =
                        pkUnit->GetReligion().GetInitiationYieldPopulation(yield);
                    int amount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                        pkCity->GetPopulation() * initiationYieldPopulation);
                    if (yield == initiationYield) {
                        amount += pkUnit->GetReligion().GetInitiationAmount();
                    }
                    if (amount > 0) {
                        player.GrantYield(yield, GameCore::FixedPoint(amount));

                        Localization::String yieldText;
                        if (yield == GameCore::YIELD_CULTURE) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_CULTURE");
                                yieldText = label;
                            }
                            yieldText << amount;
                        } else if (yield == GameCore::YIELD_FAITH) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_FAITH");
                                yieldText = label;
                            }
                            yieldText << amount;
                        } else if (yield == GameCore::YIELD_GOLD) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_GOLD");
                                yieldText = label;
                            }
                            yieldText << amount;
                        } else if (yield == GameCore::YIELD_SCIENCE) {
                            {
                                auto label = Localization::Lookup("LOC_KILL_SCIENCE");
                                yieldText = label;
                            }
                            yieldText << amount;
                        }

                        if (GameCore::Context::Globals::ObserverCanSeePlayer(player.GetID())) {
                            GameCore::Reporting::Event::Send(
                                GameCore::Reporting::Event::Type(0x45b517d6u,
                                    static_cast<uint>(yield)),
                                pkUnit->GetComponentID(), pkUnit->GetLocation(), yieldText);
                        }
                    }
                    ++it;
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
