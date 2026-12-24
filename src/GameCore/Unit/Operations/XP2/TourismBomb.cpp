#include "GameCore/Unit/Operations/XP2/TourismBomb.hpp"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc9f10
void TourismBomb::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc9f40
TourismBomb * TourismBomb::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.cpp",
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

// Linux XP2 RVA 0x2dca760
SharedParameters::InstanceRef TourismBomb::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.cpp",
        240, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dca9c0
TourismBomb::ClassParameters * TourismBomb::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dca9d0
const TourismBomb::ClassParameters * TourismBomb::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dc9fe0
bool TourismBomb::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation & kRequest,
    const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest,
    GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit || !GameCore::Rules::Tourism::CanEverTourismBomb(pkUnit)) return false;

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
            const auto descriptionText = Localization::Lookup("LOC_UNITOPERATION_TOURISMBOMB_DESCRIPTION");
            description = descriptionText;
        }
        description << GameCore::Rules::Tourism::GetTourismBombValue(pkPlot, pkUnit);
        description << deathProbability;
        GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, description);
    }

    GameCore::Requirements::Results requirements;
    if (GameCore::Rules::Tourism::CanTourismBomb(pkPlot, pkUnit, requirements)) return true;
    if (!requirements.FullFailure && bIsExclusionTest) return true;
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
                GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
        }

        GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
        const bool visible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit);
        if (visible) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x981a9186u, 0x47cab1cdu), pkUnit->GetComponentID());
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xe9615c9bu), pkUnit->GetComponentID(), pkUnit->GetLocation());
        }

        const GameCore::PlayerTypes target = pkUnit->GetPlot()->GetOwner();
        if (target != static_cast<GameCore::PlayerTypes>(-1)) {
            const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
            const auto * unitDefinition = unitDefinitions.Find(static_cast<uint32_t>(pkUnit->GetType()));
            if (unitDefinition) {
                GameCore::Definitions::GetUnit_XP2Definitions().Find(unitDefinition->GetTypeHash());

                const int tourism = GameCore::Rules::Tourism::GetTourismBombValue(pkUnit->GetPlot(), pkUnit);
                const GameCore::RockBandResultTypes result = GameCore::Rules::Tourism::GetConcertResult(pkUnit);
                const auto * resultDefinition = GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions().Find(
                    static_cast<uint32_t>(result));
                if (resultDefinition) {
                    const int albumSales = pkUnit->GetRockBand().GetAlbumSales();
                    int amount = (resultDefinition->GetTourismBomb() + albumSales + 100) * tourism / 100;

                    if (pkUnit->GetPlot()->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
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
                            GameCore::Reporting::Event::Type(0x90cac3dfu), pkUnit->GetComponentID(),
                            pkUnit->GetPlot()->GetLocation(), static_cast<int>(result), amount);
                        if (pkUnit->GetOwner() != GameCore::Game::GetInstance().GetLocalPlayer()) {
                            auto text = Localization::Lookup("LOC_ROCK_BAND_FLOAT_ON");
                            text << amount;
                            GameCore::Reporting::Event::Send(
                                GameCore::Reporting::Event::Type(0x45b517d6u), pkUnit->GetComponentID(),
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

} // namespace GameCore::Unit::Operations::XP2
