#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc9f10
void TourismBomb::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dca760
SharedParameters::InstanceRef TourismBomb::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_TourismBomb.cpp"),
        240, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dc9fe0
bool TourismBomb::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit) return false;
    if (!GameCore::Rules::Tourism::CanEverTourismBomb(pkUnit)) return false;

    if (kRequest.pkParameters) {
        const GameCore::PlotCoord location = GetParameters(kRequest.pkParameters.get())->AsLocation();
        if (location.IsValid() && location != pkUnit->GetLocation()) return false;
    }
    if (!pkUnit->CanMove()) return false;

    if (pkResults && GameCore::Context::Globals::GetGame()) {
        const int deathProbability = GameCore::Rules::Tourism::GetProbabilityUnitDies(
            pkUnit, pkPlot->GetLocation());
        Localization::String description;
        {
            description = Localization::Lookup("LOC_UNITOPERATION_TOURISMBOMB_DESCRIPTION");
        }
        description << GameCore::Rules::Tourism::GetTourismBombValue(pkPlot, pkUnit);
        description << deathProbability;
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, description);
    }

    GameCore::Requirements::Results requirements;
    if (GameCore::Rules::Tourism::CanTourismBomb(pkPlot, pkUnit, requirements) || !requirements.FullFailure && bIsExclusionTest) return true;
    if (!pkResults) return false;

    if (requirements.NeedsUnitName) {
        const auto text = Localization::Lookup("LOC_UNITOPERATION_TOURISMBOMB_REQUIRES_NAME");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (requirements.NeedsDifferentOwnerTile) {
        const auto text = Localization::Lookup("LOC_UNITOPERATION_TOURISMBOMB_DIFFERENT_OWNER");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (requirements.NeedsLocation) {
        const auto text = Localization::Lookup("LOC_UNITOPERATION_TOURISMBOMB_LOCATION");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    if (requirements.NeedsNotPlayed) {
        const auto text = Localization::Lookup("LOC_UNITOPERATION_TOURISMBOMB_NOTPLAYED");
        GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
    }
    return false;
}

// Linux XP2 RVA 0x2dca2a0
void TourismBomb::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (pkUnit && GameCore::Rules::Tourism::CanEverTourismBomb(pkUnit)) {
        if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            GameCore::Reporting::Event::Send(
                0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
        }

        GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
        const bool visible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        if (visible) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x981a9186u, 0x47cab1cdu), pkUnit->GetComponentID());
            GameCore::Reporting::Event::Send(
                0xe9615c9bu, pkUnit->GetComponentID(), pkUnit->GetLocation());
        }

        const GameCore::PlayerTypes target = pkUnit->GetPlot()->GetOwner();
        if (target != static_cast<GameCore::PlayerTypes>(-1)) {
            const auto * unitDefinition = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(pkUnit->GetType()));
            if (unitDefinition) {
                GameCore::Definitions::GetUnit_XP2Definitions().Find(unitDefinition->GetTypeHash());

                const int tourism = GameCore::Rules::Tourism::GetTourismBombValue(pkUnit->GetPlot(), pkUnit);
                const GameCore::RockBandResultTypes result = GameCore::Rules::Tourism::GetConcertResult(pkUnit);
                const auto * resultDefinition = GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions().Find(
                    static_cast<uint32_t>(result));
                if (resultDefinition) {
                    const int albumSales = pkUnit->GetRockBand().GetAlbumSales();
                    int amount = (resultDefinition->GetTourismBomb() + albumSales + 100) * tourism / 100;

                    if (static_cast<GameCore::PlayerTypes>(-1) != pkUnit->GetPlot()->GetOwner()) {
                        GameCore::Player::Instance & targetPlayer = GameCore::Context::Globals::GetPlayer(
                            pkUnit->GetPlot()->GetOwner());
                        const int peace = pkUnit->GetRockBand().GetModifiedTourismBombValueTargetPeace();
                        if (peace) {
                            amount = targetPlayer.GetDiplomacy().IsAtWarWithAnyMajorCiv()
                                ? amount : amount * (peace + 100) / 100;
                        }
                    }

                    player.EditCulture().ChangeTourismOn(target, GameCore::FixedPoint(amount));
                    player.EditCulture().RecomputeTourismOn(target);
                    pkUnit->EditRockBand().AddConcertPlot(pkUnit->GetPlot()->GetIndex());
                    GameCore::Rules::Tourism::ResolveAdditionalTourismBombEffects(
                        result, pkUnit, pkUnit->GetLocation(), amount);

                    if (visible) {
                        GameCore::Reporting::Event::Send(
                            0x90cac3dfu, pkUnit->GetComponentID(),
                            pkUnit->GetPlot()->GetLocation(), static_cast<int>(result), amount);
                        if (pkUnit->GetOwner() != GameCore::Game::GetInstance().GetLocalPlayer()) {
                            auto text = Localization::Lookup("LOC_ROCK_BAND_FLOAT_ON");
                            text << amount;
                            GameCore::Reporting::Event::Send(
                                0x45b517d6u, pkUnit->GetComponentID(),
                                pkUnit->GetLocation(), text);
                        }
                    }

                    if (auto * game = GameCore::Context::Globals::EditGame()) {
                        game->GetSignals().OnUnitTourismBomb.Dispatch(
                            pkUnit, pkUnit->GetLocation(), amount, result);
                    }

                    if (resultDefinition->IsDies()) {
                        GameCore::Unit::Manager::Edit().Kill(pkUnit, true, static_cast<GameCore::PlayerTypes>(-1));
                    } else {
                        pkUnit->FinishMoves();
                    }
                }
                kCallerData.bAction = true;
            }
        }
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2dca7f0
GameCore::Unit::Operations::Request TourismBomb::MakeRequest(const GameCore::PlotCoord & dest) {
    auto * handler = Manager::Get().GetHandlerFromHash(Types::TypeHash::TOURISM_BOMB);
    GameCore::Unit::Operations::Request request = handler
        ? GameCore::Unit::Operations::Request(GetOperationType())
        : GameCore::Unit::Operations::Request();
    if (handler) {
        request.pkParameters = handler->MakeParameters();
        static_cast<GameCore::SharedParameters::SingleLocation *>(
            handler->EditParameters(request.pkParameters.get()))->SetAsLocation(dest.x, dest.y);
    }
    return request;
}

// Linux XP2 RVA 0x2dc9f40
TourismBomb * TourismBomb::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_TourismBomb.cpp"),
        45, 51, 0) TourismBomb();
}

// Linux XP2 RVA 0x2dc9f80
UnitOperationTypes TourismBomb::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc9fb0
TourismBomb::TourismBomb() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
