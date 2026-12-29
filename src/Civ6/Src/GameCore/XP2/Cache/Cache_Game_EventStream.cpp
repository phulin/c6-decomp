#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::EventStream { class GameEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::EventStream {

using GameEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920>;

} // namespace GameCore::Cache::Game::EventStream

namespace GameCore::Cache::Game::EventStream { class GamePauseEntry; }

namespace GameCore::Cache::Game::EventStream {

using GamePauseEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384>;

} // namespace GameCore::Cache::Game::EventStream

namespace GameCore::Cache::Game::EventStream { class GamePauseEntry; }

namespace GameCore::Cache::Game::EventStream {

using GamePauseEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>;

} // namespace GameCore::Cache::Game::EventStream

namespace GameCore::Cache::Game::EventStream { class GameEntry; }

namespace GameCore::Cache::Game::EventStream {

using GameEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>;

} // namespace GameCore::Cache::Game::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"

namespace GameCore::Cache::Game::EventStream {

// Linux XP2 RVA 0x274ed50
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_EventStream.cpp"),
        34, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME");
    Dispatcher::RegisterEntryType("GAME_PAUSE");
    Dispatcher::RegisterEntryType("GAME_PROPERTY");
    RegisterEvents();
}

// Linux XP2 RVA 0x274efd0
const char * Manager::GetName() const {
    return "Game";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<GameEntry>, 1920> ms_aGameEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<GamePauseEntry>, 384> ms_aGamePauseEventInstances;

// Linux XP2 RVA 0x274efa0
void Manager::Uninitialize() {
    ms_aGameEventInstances.destroy();
    ms_aGamePauseEventInstances.destroy();
}

// Linux XP2 RVA 0x274f300
void Manager::OnGameCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Game::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x274f100
uint Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    const auto alloc = ms_aGameEventInstances.Alloc();
    auto& value = ms_aGameEventInstances[static_cast<unsigned int>(alloc)];
    GameCore::Cache::Game::Instance::Fill(pkGame, &value.data.m_kValues.m_kConstants);
    GameCore::Cache::Game::Instance::Fill(pkGame, &value.data.m_kValues.m_kVariants, false);
    value.data.m_kProperties.Copy(pkGame->GetDynamicProperties(), nullptr, false);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x274f170
uint Manager::AddPause(const GameCore::Game::Instance * pkGame, bool bState, bool bChildObjects) {
    const auto alloc = ms_aGamePauseEventInstances.Alloc();
    ms_aGamePauseEventInstances[static_cast<unsigned int>(alloc)].data.m_bNewState = bState;
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x274f240
void Manager::Destroy(GameCore::Cache::Game::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Game::EventStream::Type>(2079628353)) {
        if (eType != static_cast<GameCore::Cache::Game::EventStream::Type>(375721108)) {
            if (eType == static_cast<GameCore::Cache::Game::EventStream::Type>(-364829753)) {
                GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920> >(ms_aGameEventInstances, uiID);
                return;
            }
            return;
        }
        GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GamePauseEntry>, 384> >(ms_aGamePauseEventInstances, uiID);
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::EventStream::GameEntry>, 1920> >(ms_aGameEventInstances, uiID);
}

// Linux XP2 RVA 0x274efe0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xea4123c7;
    kList.back().m_uiAllocated = ms_aGameEventInstances.size();
    kList.back().m_uiReserved = ms_aGameEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aGameEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aGameEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x16650c94;
    kList.back().m_uiAllocated = ms_aGamePauseEventInstances.size();
    kList.back().m_uiReserved = ms_aGamePauseEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aGamePauseEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aGamePauseEventInstances.max_allocated();
}

// Linux XP2 RVA 0x274f310
void Manager::OnGamePauseChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto addPause = AddPause(GameCore::Context::Globals::GetGame(), pkEventData->iData1 != 0, false);
    if (addPause != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x16650c94, addPause));
    }
}

// Linux XP2 RVA 0x274f380
void Manager::OnGamePropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x7bf49c41, add));
    }
}

// Linux XP2 RVA 0x274f2a0
void Manager::OnTurnChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xea4123c7, add));
    }
}

// Linux XP2 RVA 0x274f1a0
void Manager::Process(GameCore::Cache::Game::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Game::EventStream::Type>(2079628353)) {
        if (eType != static_cast<GameCore::Cache::Game::EventStream::Type>(375721108)) {
            if (eType == static_cast<GameCore::Cache::Game::EventStream::Type>(-364829753) && ms_aGameEventInstances.is_element_valid(uiID)) {
                auto& value = ms_aGameEventInstances[uiID];
                auto& game = GameCore::Cache::Context::EditGame();
                game.Update(value.data);
                Destroy(eType, uiID);
                return;
            }
            return;
        }
        if (ms_aGamePauseEventInstances.is_element_valid(uiID)) {
            auto& value2 = ms_aGamePauseEventInstances[uiID];
            auto& game2 = GameCore::Cache::Context::EditGame();
            game2.Update(value2.data);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aGameEventInstances.is_element_valid(uiID)) {
        auto& value3 = ms_aGameEventInstances[uiID];
        auto& game3 = GameCore::Cache::Context::EditGame();
        game3.Update(value3.data);
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x274edc0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x21535587, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnTurnChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x11c07b90, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnTurnChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6e63a083, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnTurnChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd7b3572b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnTurnChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf16721cf, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnTurnChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc0372152, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnTurnChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x562fd140, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnGamePauseChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x4082a91e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Game::EventStream::Manager::OnGamePropertyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Game::EventStream::Manager::OnGameCacheUpdate));
}

} // namespace GameCore::Cache::Game::EventStream
