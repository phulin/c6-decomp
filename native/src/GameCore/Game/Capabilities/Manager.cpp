#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include <algorithm>
#include "GameCore/Game/Capabilities/Instance.hpp"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x29656e0
bool Manager::HasCapability(const char * name) const {
    return name && HasCapability(GameCore::Utilities::MakeHash(name));
}

// Linux XP2 RVA 0x2965360
Manager::Manager(::Database::IDatabaseConnection1* database) {
    Initialize(database);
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
