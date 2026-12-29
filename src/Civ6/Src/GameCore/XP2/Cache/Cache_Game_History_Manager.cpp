#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameHistoryManager_Reflection.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.inl"

namespace GameCore::Cache::Game::History {

// Linux XP2 RVA 0x275dd70
void Manager::Initialize(const GameCore::Game::History::Manager* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

// Linux XP2 RVA 0x275dd80
void Manager::Fill(const GameCore::Game::History::Manager* pkGame, Values& kValues, bool) {
    if (!pkGame) return;
    const auto& vMoments = pkGame->m_vkMomentList.get();
    const uint uiCount = vMoments.size();
    kValues.m_vkMoments.resize(uiCount);
    auto* pkEntry = kValues.m_vkMoments.data();
    for (uint i = 0; i < uiCount; ++i) {
        CopyMoment(*pkEntry, vMoments[i]);
        ++pkEntry;
    }
}

// Linux XP2 RVA 0x275de10
void Manager::Update(const GameCore::Game::History::Manager* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x275de40
void Manager::Check(const GameCore::Game::History::Manager* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

// Linux XP2 RVA 0x275de90
void Manager::Update(const Values& kValues) { m_kValues = kValues; }

// Linux XP2 RVA 0x275dea0
void Manager::Update(const Moment& kValues) {
    if (kValues.m_iID != -1) m_kValues.m_vkMoments.push_back(kValues);
}

// Linux XP2 RVA 0x275e010
bool Manager::Values::operator==(const Values& rhs) const {
    if (m_vkMoments.size() != rhs.m_vkMoments.size()) return false;
    for (uint i = 0; i < m_vkMoments.size(); ++i)
        if (m_vkMoments[i] != rhs.m_vkMoments[i]) return false;
    return true;
}

// Linux XP2 RVA 0x275e0a0
void Manager::CopyMoment(Moment& kDest, const GameCore::Game::History::Moment& kSrc) {
    kDest.m_eTypeHash = kSrc.m_eTypeHash;
    kDest.m_eActingPlayerID = kSrc.m_eActingPlayerID;
    // The original compares here where it should copy, so the plot is never set.
    static_cast<void>(kDest.m_kActionPlot == kSrc.m_kActionPlot);
    kDest.m_iTurn = kSrc.m_iTurn;
    kDest.m_eGameEra = kSrc.m_eGameEra;
    kDest.m_iID = kSrc.m_iID;
    kDest.m_iEraScore = kSrc.m_iEraScore;
    kDest.m_bHasEverBeenCommemorated = kSrc.m_bHasEverBeenCommemorated;
    kDest.m_kInstanceDescription = kSrc.GenerateInstanceDescription().toUTF8();
    kDest.m_vExtraData = kSrc.m_vExtraData;
}

// Linux XP2 RVA 0x275e150
void Manager::Fill(const GameCore::Game::History::Manager* pkGame, Moment& kValues, bool) {
    kValues.m_iID = -1;
    if (!pkGame) return;
    const auto& vMoments = pkGame->m_vkMomentList.get();
    if (const uint uiCount = vMoments.size()) CopyMoment(kValues, vMoments[uiCount - 1]);
}

} // namespace GameCore::Cache::Game::History

namespace GameCore::Cache::Game::History {
Manager::Manager() = default;
}

namespace GameCore::Cache::Game::History {
Manager::~Manager() = default;
}

namespace GameCore::Cache::Game::History {

// Linux XP2 RVA 0x275e000
int Manager::GetMomentCount() const {
    return m_kValues.m_vkMoments.size();
}

} // namespace GameCore::Cache::Game::History

namespace GameCore::Cache::Game::History {

// Linux XP2 RVA 0x275ded0
const GameCore::Cache::Game::History::Manager::Moment * Manager::GetMoment(int iID) const {
    if (iID >= 0) {
        if (m_kValues.m_vkMoments.size() > iID) {
            m_kValues.m_vkMoments[iID];
            if (m_kValues.m_vkMoments[iID].m_iID == iID) return &m_kValues.m_vkMoments[iID];
            GameCore::GameHistoryManager::Reflection::Moment1 * it2 = const_cast<GameCore::GameHistoryManager::Reflection::Moment1 *>(m_kValues.m_vkMoments.begin());
            while (it2 != m_kValues.m_vkMoments.end()) {
                if (it2 && it2->m_iID == iID) return it2;
                ++it2;
            }
            return nullptr;
        }
        GameCore::GameHistoryManager::Reflection::Moment1 * it3 = const_cast<GameCore::GameHistoryManager::Reflection::Moment1 *>(m_kValues.m_vkMoments.begin());
        while (it3 != m_kValues.m_vkMoments.end()) {
            if (it3 && it3->m_iID == iID) return it3;
            ++it3;
        }
        return nullptr;
    }
    GameCore::GameHistoryManager::Reflection::Moment1 * it4 = const_cast<GameCore::GameHistoryManager::Reflection::Moment1 *>(m_kValues.m_vkMoments.begin());
    while (it4 != m_kValues.m_vkMoments.end()) {
        if (it4 && it4->m_iID == iID) return it4;
        ++it4;
    }
    return nullptr;
}

} // namespace GameCore::Cache::Game::History

namespace GameCore::Cache::Game::History {

// Linux XP2 RVA 0x275deb0
GameCore::MomentTypes Manager::GetMomentType(int iID) const {
    const auto* moment = GetMoment(iID);
    if (moment) return moment->m_eTypeHash;
    return static_cast<GameCore::MomentTypes>(-1);
}

} // namespace GameCore::Cache::Game::History
