#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"

#include <algorithm>

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965ae0
PlayerAllowances::PlayerAllowances() = default;

// Linux XP2 RVA 0x29667f0
PlayerAllowances::PlayerAllowances(const PlayerAllowances&) = default;

// Linux XP2 RVA 0x29652b0
Simulation::Capabilities::Int PlayerAllowances::Get(Simulation::Capabilities::Int player) const noexcept {
    const auto index = static_cast<std::uint32_t>(player);
    return index < values_.size() ? values_[index] : 0;
}

// Linux XP2 RVA 0x29652d0
void PlayerAllowances::Set(Simulation::Capabilities::Int player, Simulation::Capabilities::Int allowance) noexcept {
    const auto index = static_cast<std::uint32_t>(player);
    if (index < values_.size()) values_[index] = allowance;
}

// Linux XP2 RVA 0x29652f0
void PlayerAllowances::ClearTo(std::uint32_t count, Simulation::Capabilities::Int allowance) {
    values_.assign(count, allowance);
}

// Linux XP2 RVA 0x2965310
bool PlayerAllowances::operator==(const PlayerAllowances& other) const noexcept {
    return values_ == other.values_;
}

} // namespace GameCore::Game::Capabilities

namespace Simulation::Capabilities {

// Linux XP2 RVA 0x2965ac0
Instance::Instance(Hash type) noexcept : type_(type) {}

// Linux XP2 RVA 0x2965af0
Hash Instance::GetType() const noexcept {
    return type_;
}

// Linux XP2 RVA 0x2965b00
void Instance::SetAllowances(const GameCore::Game::Capabilities::PlayerAllowances* allowances) noexcept {
    allowances_ = allowances;
}

// Linux XP2 RVA 0x2965b70
Int Instance::GetAllowance(Int player) const noexcept {
    return allowances_ ? allowances_->Get(player) : 1;
}

// Linux XP2 RVA 0x2966370
bool Instance::operator<(const Instance& other) const noexcept {
    return type_ < other.type_;
}

// Linux XP2 RVA 0x29669b0
bool InstanceComparator::operator()(const Instance& row, Hash type) const noexcept {
    return row.GetType() < type;
}

// Linux XP2 RVA 0x29669c0
bool InstanceComparator::operator()(const Instance& a, const Instance& b) const noexcept {
    return a.GetType() < b.GetType();
}

}

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x29657c0
const Manager& Manager::Get(const Simulation::Components::Context* context) {
    if (context) return context->capabilities;
    static const Manager fallback;
    return fallback;
}

// Linux XP2 RVA 0x2965850
Manager& Manager::Edit(Simulation::Components::Context* context) {
    if (context) return context->capabilities;
    static Manager fallback;
    return fallback;
}

} // namespace GameCore::Game::Capabilities

namespace Simulation::Capabilities {

// Linux XP2 RVA 0x2965910
const GameCore::Game::Capabilities::Manager& Get(const Components::Context* context) {
    return GameCore::Game::Capabilities::Manager::Get(context);
}

}

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965360
Manager::Manager(const Simulation::Capabilities::Rules* rules) {
    Initialize(rules);
}

// Linux XP2 RVA 0x29653b0
void Manager::Initialize(const Simulation::Capabilities::Rules* rules) {
    instances_.clear();
    shared_.clear();
    if (!rules) return;
    if (rules->count && rules->rows_available) {
        instances_.reserve(*rules->count);
        for (Simulation::Capabilities::Hash type : rules->hashes) instances_.emplace_back(type);
    }
    std::sort(instances_.begin(), instances_.end());
}

// Linux XP2 RVA 0x2965520
void Manager::Initialize(const GameCore::Configuration::Game::Instance& config) {
    IntializePlayerAllowances(config);
}

// Linux XP2 RVA 0x2965530
void Manager::IntializePlayerAllowances(const GameCore::Configuration::Game::Instance& config) {
    if (!engine) return;
    // Avoid retaining dangling pointers if the supplied utility throws.
    for (auto& row : instances_) row.SetAllowances(nullptr);
    shared_.clear();
    PlayerAllowances values;
    for (auto& row : instances_) {
        values.ClearTo(65, 1);
        for (Simulation::Capabilities::Int id = 0; id < static_cast<Simulation::Capabilities::Int>(config.slots.size()); ++id) {
            if (config.slots[id].IsParticipant()) values.Set(id, engine(id, row.GetType()));
        }
        row.SetAllowances(GetSharedAllowance(values));
    }
}

// Linux XP2 RVA 0x2965670
const PlayerAllowances* Manager::GetSharedAllowance(const PlayerAllowances& values) {
    const auto it = std::find(shared_.begin(), shared_.end(), values);
    if (it != shared_.end()) return &*it;
    shared_.push_back(values);
    return &shared_.back();
}

// Linux XP2 RVA 0x29656e0
bool Manager::HasCapability(const char* name) const {
    return name && HasCapability(GameCore::Utilities::MakeHash(name));
}

// Linux XP2 RVA 0x2965700
bool Manager::HasCapability(Simulation::Capabilities::Hash type) const {
    const auto [first, last] = std::equal_range(instances_.begin(), instances_.end(),
                                               type, Simulation::Capabilities::InstanceComparator{});
    return first != last;
}

// Linux XP2 RVA 0x2965730
Simulation::Capabilities::Int Manager::GetAllowance(Simulation::Capabilities::Int player, const char* name) const {
    return name ? GetAllowance(player, GameCore::Utilities::MakeHash(name)) : 0;
}

// Linux XP2 RVA 0x2965760
Simulation::Capabilities::Int Manager::GetAllowance(Simulation::Capabilities::Int player, Simulation::Capabilities::Hash type) const {
    const auto [first, last] = std::equal_range(instances_.begin(), instances_.end(),
                                               type, Simulation::Capabilities::InstanceComparator{});
    if (first != last) return first->GetAllowance(player);
    return engine ? engine(player, type) : 0;
}

// XP2 pending 0x290deb0
void Manager::Destruct() {
    /* XP2 assembly
    0x290deb0: push   rbx
    0x290deb1: mov    rbx,rdi
    0x290deb4: lea    rdi,[rbx+0x18]
    0x290deb8: call   1e0a8b0 <std::__1::__list_imp<GameCore::Game::Capabilities::PlayerAllowances, std::__1::allocator<GameCore::Game::Capabilities::PlayerAllowances> >::~__list_imp()@plt>
    0x290debd: mov    rdi,rbx
    0x290dec0: pop    rbx
    0x290dec1: jmp    1fb2f70 <std::__1::__vector_base<GameCore::Game::Capabilities::Instance, std::__1::allocator<GameCore::Game::Capabilities::Instance> >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x290deb0);
}

// Linux XP2 RVA 0x29658e0
const GameCore::Game::Capabilities::Manager & Manager::GetInstance() {
    const auto* context = GameCore::Context::Globals::GetContext();
    return context ? *context->GetCapabilities() : Get(nullptr);
}

// Linux XP2 RVA 0x29658f0
bool Manager::HasInstance() {
    const auto* context = GameCore::Context::Globals::GetContext();
    return context && context->GetCapabilities();
}

// XP2 pending 0x290df70
void PlayerAllowances::Destruct() {
    /* XP2 assembly
    0x290df70: jmp    1e1e840 <std::__1::__vector_base<GameCore::AllowanceTypes, std::__1::allocator<GameCore::AllowanceTypes> >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x290df70);
}

void Manager::Initialize(const Simulation::Capabilities::Rules& rules) { Initialize(&rules); }

} // namespace GameCore::Game::Capabilities
