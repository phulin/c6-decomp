#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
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
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"

namespace GameCore::Cache::Game::Economic {

bool Manager::GetMapResourceList(ResourceArray& out) const {
    for (uint i = 0; i < m_kValues.m_aMapResources.size(); ++i)
        out.push_back(m_kValues.m_aMapResources[i]);
    return out.size() != 0;
}

int Manager::GetNumControlledResources(PlayerTypes player, ResourceTypes resource) const {
    return m_kValues.m_aPlayerControlledResources[static_cast<uint>(player)][static_cast<uint>(resource)];
}

PlayerTypes Manager::GetResourceMonopolyPlayer(ResourceTypes resource) const {
    return m_kValues.m_aResourceMonopolies[static_cast<uint>(resource)].m_ePlayer;
}

bool Manager::IsResourceMonopoly(ResourceTypes resource) const {
    return GetResourceMonopolyPlayer(resource) != PlayerTypes(-1);
}

::String::BasicU8 Manager::GetCorporationName(PlayerTypes player, ResourceTypes resource) const {
    if (player != PlayerTypes(-1) && resource != ResourceTypes(-1)) {
        for (const auto corporation : m_kValues.m_aPlayerCorporations)
            if (corporation.m_ePlayer == player && corporation.m_eResource == resource)
                return corporation.m_sName;
    }
    return ::String::BasicU8(::String::Base<::String::UTF8>::EmptyString);
}

void Manager::GetPlayerIndustries(PlayerTypes player, ResourceArray& out) const {
    if (player == PlayerTypes(-1)) return;
    out.clear();
    for (const auto item : m_kValues.m_aPlayerIndustries)
        if (item.m_ePlayer == player) out.push_back(static_cast<int>(item.m_eResource));
}

bool Manager::HasIndustry(PlayerTypes player) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerIndustries)
            if (item.m_ePlayer == player) return true;
    }
    return false;
}

bool Manager::HasIndustryOf(PlayerTypes player, ResourceTypes resource) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerIndustries)
            if (item.m_ePlayer == player && item.m_eResource == resource) return true;
    }
    return false;
}

bool Manager::CanHaveIndustry(PlayerTypes player, ResourceTypes resource) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    if (player != PlayerTypes(-1))
        result = GameCore::Game::Economic::Manager::Get().CanHaveIndustry(player, resource, nullptr);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

void Manager::GetPlayerCorporations(PlayerTypes player, ResourceArray& out) const {
    if (player == PlayerTypes(-1)) return;
    out.clear();
    for (const auto item : m_kValues.m_aPlayerCorporations)
        if (item.m_ePlayer == player) out.push_back(static_cast<int>(item.m_eResource));
}

bool Manager::HasCorporation(PlayerTypes player) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerCorporations)
            if (item.m_ePlayer == player) return true;
    }
    return false;
}

bool Manager::HasCorporationOf(PlayerTypes player, ResourceTypes resource) const {
    if (player != PlayerTypes::NO_PLAYER) {
        for (const auto item : m_kValues.m_aPlayerCorporations)
            if (item.m_ePlayer == player && item.m_eResource == resource) return true;
    }
    return false;
}

bool Manager::CanHaveCorporation(PlayerTypes player, ResourceTypes resource) const {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    bool result = false;
    if (player != PlayerTypes(-1))
        result = GameCore::Game::Economic::Manager::Get().CanHaveCorporation(player, resource, nullptr);
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return result;
}

} // namespace GameCore::Cache::Game::Economic
#endif

namespace GameCore::Cache::Game::Economic {

// Linux XP2 RVA 0x2747e50
void Manager::Initialize(const GameCore::Game::Economic::Manager* pkParent, bool) {
    m_pkParent = pkParent;
    Update(pkParent, false, false);
}

// Linux XP2 RVA 0x2747e70
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2747e80
void Manager::Fill(const GameCore::Game::Economic::Manager* pkEconomicManager, Values& kValues) {
    if (!pkEconomicManager || !pkEconomicManager->IsActive()) return;
    kValues.m_aMapResources.clear();
    pkEconomicManager->GetMapResources(kValues.m_aMapResources);
    kValues.m_aResourceMonopolies.clear();
    pkEconomicManager->GetResourceMonopolies(kValues.m_aResourceMonopolies);
    kValues.m_aPlayerControlledResources.clear();
    pkEconomicManager->GetPlayerControlledResources(kValues.m_aPlayerControlledResources);
    kValues.m_aPlayerIndustries.clear();
    pkEconomicManager->GetPlayerIndustries(kValues.m_aPlayerIndustries);
    kValues.m_aPlayerCorporations.clear();
    pkEconomicManager->GetPlayerCorporations(kValues.m_aPlayerCorporations);
}

} // namespace GameCore::Cache::Game::Economic
