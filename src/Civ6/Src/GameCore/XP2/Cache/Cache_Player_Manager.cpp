#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"

namespace GameCore::Cache::Player {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x27e3910
void Manager::ClearLists() {
    m_aAlivePlayers.clear();
    m_aAlivePlayerIDs.clear();
    m_aWasEverAlivePlayers.clear();
    m_aWasEverAlivePlayerIDs.clear();
    m_aAliveMajorCivs.clear();
    m_aAliveMajorCivIDs.clear();
    m_aWasEverAliveMajorCivs.clear();
    m_aWasEverAliveMajorCivIDs.clear();
    m_aAliveMinorCivs.clear();
    m_aAliveMinorCivIDs.clear();
    m_aAliveBarbarianCivs.clear();
    m_aAliveBarbarianCivIDs.clear();
}

// Linux XP2 RVA 0x27e36e0
Manager::Manager() {
    ms_pkInstance = this;
    m_eLocalPlayer = PlayerTypes::NO_PLAYER;
    m_eLocalObserver = PlayerTypes::NO_PLAYER;
    m_bIsInitialized = false;
    ClearLists();
}

// Linux XP2 RVA 0x27e42e0
Manager& Manager::GetInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x27e3ce0
void Manager::Uninitialize() {
    for (const auto& player : m_aAllocatedPlayers) {
        if (!player) continue;
        const auto id = player->GetID();
        player->Uninitialize();
        DeallocateInstance(id, player.get());
    }
    m_aAllocatedPlayers.clear();
    m_bIsInitialized = false;
}

// Linux XP2 RVA 0x27e3cd0
void Manager::InitializeLists() {
    UpdateLists();
}

// Linux XP2 RVA 0x27e41e0
bool Manager::IsAlive(GameCore::PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsAlive();
    return false;
}

// Linux XP2 RVA 0x27e4220
bool Manager::IsBarbarian(GameCore::PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsBarbarian();
    return false;
}

// Linux XP2 RVA 0x27e4260
bool Manager::IsMajor(GameCore::PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsMajor();
    return false;
}

// Linux XP2 RVA 0x27e4120
void Manager::Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects) {
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (kEventData.m_bState) {
        auto& player = instance.GetPlayer(kEventData.m_ePlayer);
        auto* validPlayer = EditValidPlayer(kEventData.m_ePlayer);
        (!validPlayer ? AllocateInstance(kEventData.m_ePlayer) : validPlayer)->Initialize(&player, bUpdateChildObjects);
        GameCore::Cache::Map::Player::Visibility::Manager::GetInstance().InitializePlayer(kEventData.m_ePlayer, true);
    } else {
        if (IsValid(kEventData.m_ePlayer)) {
            GameCore::Cache::Map::Player::Visibility::Manager::GetInstance().UninitializePlayer(kEventData.m_ePlayer);
            auto* validPlayer2 = EditValidPlayer(kEventData.m_ePlayer);
            if (validPlayer2) {
                validPlayer2->Uninitialize();
                DeallocateInstance(kEventData.m_ePlayer, validPlayer2);
            }
        }
    }
    UpdateLists();
}

// Linux XP2 RVA 0x27e4100
void Manager::Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects) {
    m_eLocalPlayer = kEventData.m_eLocalPlayer;
    m_eLocalObserver = kEventData.m_eLocalObserver;
    UpdateLists();
}

// Linux XP2 RVA 0x27e3e30
void Manager::Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck) {
    m_eLocalPlayer = pkManager->GetLocalPlayer();
    m_eLocalObserver = pkManager->GetLocalObserver();
    for (auto& wasEverAliveID : pkManager->GetWasEverAliveIDs()) {
        auto& player = EditPlayer(wasEverAliveID);
        player.Update(&pkManager->GetPlayer(wasEverAliveID), bUpdateChildObjects, bSyncCheck);
    }
    UpdateLists();
}

// Linux XP2 RVA 0x27e39b0
void Manager::Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects) {
    m_bIsInitialized = true;
    m_eLocalPlayer = pkManager->GetLocalPlayer();
    m_eLocalObserver = pkManager->GetLocalObserver();
    m_aIDToIndex.clear();
    m_aIDToIndex.resize(65, -1);
    m_aIDToID.clear();
    m_aIDToID.resize(65, static_cast<GameCore::PlayerTypes>(-1));
    m_aIDToPlayer.clear();
    m_aIDToPlayer.resize(65, nullptr);
    m_aIndexToPlayer.clear();
    m_aIndexToPlayer.resize(65, nullptr);
    for (auto id : pkManager->GetWasEverAliveIDs())
        AllocateInstance(id)->Initialize(&pkManager->GetPlayer(id), bInitializeChildObjects);
    InitializeLists();
}

} // namespace GameCore::Cache::Player

#include "EASTL/fixed_vector.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e3f00
void Manager::UpdateLists() {
    ClearLists();
    if (m_aIDToIndex.size() < 64) return;
    for (uint i = 0; i < 64; ++i) {
        const int iIndex = m_aIDToIndex[i];
        if (iIndex < 0) continue;
        Instance* pkPlayer = m_aAllocatedPlayers[iIndex].get();
        if (!pkPlayer || !pkPlayer->IsInitialized()) continue;
        const PlayerTypes ePlayer = pkPlayer->GetID();
        if (pkPlayer->IsAlive()) {
            m_aAlivePlayers.push_back(pkPlayer);
            m_aAlivePlayerIDs.push_back(ePlayer);
            if (pkPlayer->IsMajor()) {
                m_aAliveMajorCivs.push_back(pkPlayer);
                m_aAliveMajorCivIDs.push_back(ePlayer);
            } else if (pkPlayer->IsBarbarian()) {
                m_aAliveBarbarianCivs.push_back(pkPlayer);
                m_aAliveBarbarianCivIDs.push_back(ePlayer);
            } else {
                m_aAliveMinorCivs.push_back(pkPlayer);
                m_aAliveMinorCivIDs.push_back(ePlayer);
            }
        }
        m_aWasEverAlivePlayers.push_back(pkPlayer);
        m_aWasEverAlivePlayerIDs.push_back(ePlayer);
        if (pkPlayer->IsMajor()) {
            m_aWasEverAliveMajorCivs.push_back(pkPlayer);
            m_aWasEverAliveMajorCivIDs.push_back(ePlayer);
        }
    }
}

// Linux XP2 RVA 0x27e3d80
void Manager::DeallocateInstance(GameCore::PlayerTypes ePlayer, GameCore::Cache::Player::Instance * pkInstance) {
    if (ePlayer == PlayerTypes::NO_PLAYER || !pkInstance) return;
    const int iIndex = m_aIDToIndex[static_cast<unsigned int>(ePlayer)];
    if (iIndex >= 0) {
        m_aIndexToPlayer[iIndex] = nullptr;
        m_aAllocatedPlayers[iIndex].reset();
    } else {
        delete pkInstance;
    }
    m_aIDToPlayer[static_cast<int>(ePlayer)] = nullptr;
    m_aIDToIndex[static_cast<unsigned int>(ePlayer)] = -1;
    m_aIDToID[static_cast<unsigned int>(ePlayer)] = PlayerTypes::NO_PLAYER;
}

} // namespace GameCore::Cache::Player
