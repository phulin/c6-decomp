#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include <algorithm>
#include "ASL/StdLib/Sort.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Game/Capabilities/Instance.inl"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.inl"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/Capabilities/Manager.cpp.h"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x29656e0
bool Manager::HasCapability(const char * name) const {
    return name && HasCapability(GameCore::Utilities::MakeHash(name));
}

// Linux XP2 RVA 0x2965360
Manager::Manager(::Database::IDatabaseConnection1* database) {
    Initialize(database);
}

// Linux XP2 RVA 0x29653b0
void Manager::Initialize(::Database::IDatabaseConnection1* database) {
    m_Capabilities.clear();
    m_kSharedPlayerAllowances.clear();
    if (database) {
        const char* const szCountSQL = "SELECT Count(*) FROM GameCapabilities";
        const char* const szSQL = "SELECT T.Hash FROM GameCapabilities GC INNER JOIN Types T on GC.GameCapability = T.Type";
        Database::QueryPtr qCapabilityCount(database->Query(szCountSQL, -1));
        Database::QueryPtr qManager(database->Query(szSQL, -1));
        if (qCapabilityCount && qManager && qCapabilityCount->Step()) {
            const int size = qCapabilityCount->GetInt(0);
            m_Capabilities.reserve(size);
            while (qManager->Step()) {
                const uint uiHash = qManager->GetInt(0);
                m_Capabilities.push_back(Instance(uiHash));
            }
        }
        ASL::StdLib::Sort::sort(m_Capabilities.begin(), m_Capabilities.end());
    }
}

// Linux XP2 RVA 0x2965530
void Manager::IntializePlayerAllowances() {
    GameCore::Interfaces::IEngineUtility1* pkIApp = Context::Globals::GetEngineUtility();
    if (pkIApp) {
        m_kSharedPlayerAllowances.clear();
        PlayerAllowances kPlayerAllowances;
        for (auto& kCapability : m_Capabilities) {
            kPlayerAllowances.ClearTo(65, AllowanceTypes::Full);
            for (PlayerTypes ePlayer : GameCore::Configuration::Game::GetInstance().GetParticipantsIDs()) {
                AllowanceTypes eAllowance = pkIApp->GetCapabilityAllowance(ePlayer, kCapability.GetType());
                kPlayerAllowances.Set(ePlayer, eAllowance);
            }
            kCapability.SetAllowances(GetSharedAllowance(kPlayerAllowances));
        }
    }
}

// Linux XP2 RVA 0x290deb0
Manager::~Manager() = default;

// Linux XP2 RVA 0x2965520
void Manager::Initialize(Game::IInstance*) {
    IntializePlayerAllowances();
}

// Linux XP2 RVA 0x2965670
const PlayerAllowances* Manager::GetSharedAllowance(const PlayerAllowances& allowances) {
    for (const auto& shared : m_kSharedPlayerAllowances)
        if (shared == allowances) return &shared;
    m_kSharedPlayerAllowances.push_back(allowances);
    return &m_kSharedPlayerAllowances.back();
}

// Linux XP2 RVA 0x2965700
bool Manager::HasCapability(uint32_t hash) const {
    const auto range = std::equal_range(m_Capabilities.begin(), m_Capabilities.end(), hash, InstanceComparator{});
    return range.first != range.second;
}

// Linux XP2 RVA 0x2965730
AllowanceTypes Manager::GetAllowance(PlayerTypes player, const char* name) const {
    return name ? GetAllowance(player, Utilities::MakeHash(name)) : AllowanceTypes::None;
}

// Linux XP2 RVA 0x2965760
AllowanceTypes Manager::GetAllowance(PlayerTypes player, uint32_t hash) const {
    const auto range = std::equal_range(m_Capabilities.begin(), m_Capabilities.end(), hash, InstanceComparator{});
    if (range.first != range.second) return range.first->GetAllowance(player);
    auto* engine = Context::Globals::GetEngineUtility();
    return engine ? engine->GetCapabilityAllowance(player, hash) : AllowanceTypes::None;
}

// Linux XP2 RVA 0x29657c0
const Manager& Manager::Get() {
    if (auto* context = Context::Globals::GetContext()) return *context->GetCapabilities();
    static const Manager ms_kEmpty(nullptr);
    return ms_kEmpty;
}

// Linux XP2 RVA 0x2965850
Manager& Manager::Edit() {
    if (auto* context = Context::Globals::EditContext()) return *context->EditCapabilities();
    static Manager ms_kEmpty(nullptr);
    return ms_kEmpty;
}

// Linux XP2 RVA 0x29658e0
const Manager& Manager::GetInstance() {
    return Get();
}

// Linux XP2 RVA 0x29658f0
bool Manager::HasInstance() {
    auto* context = Context::Globals::GetContext();
    return context && context->GetCapabilities();
}

} // namespace GameCore::Game::Capabilities
