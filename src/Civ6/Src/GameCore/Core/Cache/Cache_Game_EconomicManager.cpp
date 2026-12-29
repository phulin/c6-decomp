#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"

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

namespace GameCore::Cache::Game::Economic {

Manager::~Manager() = default;

void Manager::Update(const GameCore::Game::Economic::Manager* pkEconomicManager, bool, bool) {
    Fill(pkEconomicManager, m_kValues);
}

} // namespace GameCore::Cache::Game::Economic

#ifdef _MSC_VER
namespace GameCore::Cache::Game::Economic {

__declspec(noinline) void Manager::Update(const EventStream::Entry&) { Update(m_pkParent, false, false); }

} // namespace GameCore::Cache::Game::Economic
#endif

namespace GameCore::Cache::Game::Economic {

Manager::Manager() = default;

} // namespace GameCore::Cache::Game::Economic
