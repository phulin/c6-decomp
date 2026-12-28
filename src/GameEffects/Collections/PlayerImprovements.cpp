#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Collections/PlayerImprovements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerImprovements.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23418a0
const char* PlayerImprovements::GetTypeName() { return "COLLECTION_PLAYER_IMPROVEMENTS"; }

// Linux XP2 RVA 0x23418b0
void PlayerImprovements::GetTypeInfo(TypeInfo&) {}



// Linux XP2 RVA 0x23418c0
bool PlayerImprovements::GetItems(ModifierObjectReferenceList& items) {
    const auto* map = GameCore::Context::Globals::GetMap();
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto* player = owner->GetPlayer();
    if (!player) return true;
    for (int index : player->GetImprovements().GetImprovementPlots()) {
        const auto* plot = map->GetPlot(index);
        if (!plot || plot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT ||
            plot->GetImprovement().IsPillaged()) continue;
        items.emplace_back(MakeObject(ImprovementReference(plot, plot->GetImprovementType())));
    }
    return true;
}

// Linux XP2 RVA 0x2341a30
bool PlayerImprovements::OnInitialize(const CollectionParameters& parameters) {
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    auto& signals = parameters.GameEffects.GetSignals();
    OnImprovementConstructedEventHandle = signals.OnImprovementConstructed.Subscribe(
        // Linux XP2 RVA 0x23fb9b0
        [this, id](GameCore::Map::Plot::Instance* plot,
                   const GameCore::ImprovementInitializationParameters& params) {
            if (params.m_eBuilder == id) SimpleCollection::AddItem(MakeObject(ImprovementReference(plot, params.m_eType)));
        });
    OnImprovementPillagedEventHandle = signals.OnImprovementPillaged.Subscribe(
        // Linux XP2 RVA 0x23fbaf0
        [this, id](GameCore::Map::Plot::Instance* plot,
                   GameCore::ImprovementTypes type) {
            if (plot->GetImprovementOwner() == id) SimpleCollection::RemoveItem(MakeObject(ImprovementReference(plot, type)));
        });
    OnImprovementRepairedEventHandle = signals.OnImprovementRepaired.Subscribe(
        // Linux XP2 RVA 0x23fbc40
        [this, id](GameCore::Map::Plot::Instance* plot,
                   GameCore::ImprovementTypes type) {
            if (plot->GetImprovementOwner() == id) SimpleCollection::AddItem(MakeObject(ImprovementReference(plot, type)));
        });
    OnImprovementDestroyedEventHandle = signals.OnImprovementDestroyed.Subscribe(
        // Linux XP2 RVA 0x23fbd90
        [this, id](GameCore::Map::Plot::Instance* plot,
                   GameCore::PlayerTypes previous, GameCore::ImprovementTypes type, bool pillaged) {
            if (previous == id && !pillaged) SimpleCollection::RemoveItem(MakeObject(ImprovementReference(plot, type)));
        });
    OnTileAnnexedEventHandle = signals.OnPlotAnnexed.Subscribe(
        // Linux XP2 RVA 0x23fbef0
        [this, id](GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::Map::Plot::Instance* plot,
                   GameCore::Player::CityID) {
            if (plot->GetImprovementOwner() != id) return;
            if (plot->GetImprovement().IsValid() && !plot->GetImprovement().IsPillaged())
                SimpleCollection::AddItem(MakeObject(ImprovementReference(plot, plot->GetImprovementType())));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerImprovements.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>> autoregPlayerImprovements;
}

namespace GameEffects::Collections {

PlayerImprovements::~PlayerImprovements() {
    OnImprovementConstructedEventHandle.Unsubscribe();
    OnImprovementPillagedEventHandle.Unsubscribe();
    OnImprovementRepairedEventHandle.Unsubscribe();
    OnImprovementDestroyedEventHandle.Unsubscribe();
    OnTileAnnexedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Collections
