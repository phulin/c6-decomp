#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/SpreadReligion.cpp.h"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE; }

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8550
void SpreadReligion::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc8650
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
            const auto * const pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
            if (pkReligion) {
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
                    int iAmount = pkUnit->GetReligion().GetInitiationYieldPopulation(eYieldType) *
                        pkCity->GetPopulation();
                    iAmount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iAmount);
                    if (eYieldType == eInitiationYield) {
                        iAmount += pkUnit->GetReligion().GetInitiationAmount();
                    }
                    if (iAmount > 0) {
                        player.GrantYield(eYieldType, iAmount);

                        Localization::String yieldText;
                        if (eYieldType == GameCore::YIELD_CULTURE) {
                            yieldText = Localization::Lookup("LOC_KILL_CULTURE");
                            yieldText << iAmount;
                        } else if (eYieldType == GameCore::YIELD_FAITH) {
                            yieldText = Localization::Lookup("LOC_KILL_FAITH");
                            yieldText << iAmount;
                        } else if (eYieldType == GameCore::YIELD_GOLD) {
                            yieldText = Localization::Lookup("LOC_KILL_GOLD");
                            yieldText << iAmount;
                        } else if (eYieldType == GameCore::YIELD_SCIENCE) {
                            yieldText = Localization::Lookup("LOC_KILL_SCIENCE");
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

} // namespace GameCore::Unit::Operations::XP2
