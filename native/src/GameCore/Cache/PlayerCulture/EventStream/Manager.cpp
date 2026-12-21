#include "GameCore/Player/Manager.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cc3f0
const char * Manager::GetName() const {
    return "PlayerCulture";
}

} // namespace GameCore::Cache::PlayerCulture::EventStream

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cc6e0
void Manager::PublishUpdate(uint hEvent, PlayerTypes ePlayer) {
    auto* player = GameCore::Player::Manager::GetInstance().EditValidPlayer(ePlayer);
    if (!player) return;
    const auto id = Add(player, false);
    if (id == ~0u) return;
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        hEvent, GameCore::Events::CacheEventStreamID(0x3afc843a, id));
}

} // namespace GameCore::Cache::PlayerCulture::EventStream
