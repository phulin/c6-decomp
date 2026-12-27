#include "GameEffects/Collections/PlayerPlotYields.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/PlotYields.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/PlayerPlotYields.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2341dd0
const char* PlayerPlotYields::GetTypeName() { return "COLLECTION_PLAYER_PLOT_YIELDS"; }

// Linux XP2 RVA 0x2341de0
void PlayerPlotYields::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2341d50
// Linux XP2 RVA 0x2341db0
PlayerPlotYields::~PlayerPlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2341df0
bool PlayerPlotYields::GetItems(ModifierObjectReferenceList& items) {
    if (!m_PlotYields) return true;
    const auto& collection = m_PlotYields->GetCollection();
    items.reserve(collection.size());
    for (const auto& object : collection)
        if (ObjectRelevant(object)) items.emplace_back(object);
    return true;
}

// Linux XP2 RVA 0x2341ec0
bool PlayerPlotYields::OnInitialize(const CollectionParameters& parameters) {
    m_PlotYields = nullptr;
    m_ePlayer = GameCore::PlayerTypes::NO_PLAYER;
    if (auto* player = GetOwner()->QueryInterface<IPlayerInterface>())
        m_ePlayer = player->GetPlayerId();
    if (m_ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
        m_PlotYields = &parameters.GameEffects.GetPlotYields();
        m_OnPlotYieldsCollectionItemAddedEventHandle = m_PlotYields->GetCollectionItemAddedEvent().Subscribe(
            // Linux XP2 RVA 0x23fc080
            [this](const ModifierObjectReference& object) {
                if (ObjectRelevant(object)) SimpleCollection::AddItem(object);
            });
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2341e90
bool PlayerPlotYields::ObjectRelevant(const ModifierObjectReference& object) const {
    if (auto* subject = object->QueryInterface<IPlayerInterface>()) {
        if (m_ePlayer == subject->GetPlayerId()) return true;
    }
    return false;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/PlayerPlotYields.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>> autoregPlayerPlotYields;
}
