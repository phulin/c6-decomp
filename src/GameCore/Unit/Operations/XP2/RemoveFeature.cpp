#include "GameCore/Unit/Operations/XP2/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc72b0
void RemoveFeature::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc72e0
RemoveFeature * RemoveFeature::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveFeature.cpp",
        35, 51, 0) RemoveFeature();
}

// Linux XP2 RVA 0x2dc7350
UnitOperationTypes RemoveFeature::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc7380
RemoveFeature::RemoveFeature() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc73b0
void RemoveFeature::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb6b48d9cu), pkUnit->GetX(), pkUnit->GetY());
    }

    GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const GameCore::FeatureTypes feature = pkUnit->GetPlot()->GetFeatureType();
    if (feature == static_cast<GameCore::FeatureTypes>(-1)) return;

    const bool visible = GameCore::Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    if (visible) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x981a9186u, 0xb208f5a8u), pkUnit->GetComponentID());
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x878cd252u), pkUnit->GetLocation(), 0);

    GameCore::Map::Terrain::Builder & terrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    terrainBuilder.SetFeatureType(GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()),
        static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
    GameCore::Context::Globals::GetGame()->GetSignals().OnFeatureRemoved.Dispatch(
        GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()), feature);

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    int yield = 0;
    if (!GameCore::Context::Globals::GetMap()->GetPlot(location)->HasFeatureBeenAdded()) {
        yield = ObtainYield(&player, feature, pkUnit);
    }

    if (player.GetReligion().GetFaithHarvestModifier() > 0 && yield > 0) {
        GameCore::FixedPoint faithModifier(player.GetReligion().GetFaithHarvestModifier());
        GameCore::FixedPoint faith = GameCore::FixedPoint(yield) *
            (faithModifier / GameCore::FixedPoint(100));
        player.EditReligion().ChangeFaithBalance(faith);

        if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String floater = Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER");
            floater << faith.AsInt();
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_FAITH)),
                pkUnit->GetComponentID(), location, floater);
        }
    }

    const int extraGold = player.GetChopExtraYield(feature, GameCore::YIELD_GOLD);
    if (yield > 0 && extraGold > 0) {
        player.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(yield));

        if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String floater = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
            floater << yield;
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(GameCore::YIELD_GOLD)),
                pkUnit->GetComponentID(), location, floater);
        }
    }

    pkUnit->ChangeBuildCharges(-1);
    if (pkUnit->GetBuildCharges() <= 0 && !pkUnit->IsCombat()) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc1300ee7u), pkUnit->GetComponentID(), 0);
        player.EditUnits().DelayedDestroy(pkUnit);
    } else {
        pkUnit->FinishMoves();
    }
    kCallerData.bAction = true;
}

} // namespace GameCore::Unit::Operations::XP2
