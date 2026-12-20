#include "GameCore/AI/Control/Handle.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/Barbarian/Manager.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x20182e0
Handle::Handle() {
    m_contract = nullptr;
    m_player = PlayerTypes{-1};
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x20182f0
Handle::~Handle() {
    Release();
}

// Linux XP2 RVA 0x20183c0
Handle::Handle(GameCore::AI::Control::Handle && other)
    : Handle() {
    *this = std::move(other);
}

// Linux XP2 RVA 0x20184a0
void Handle::InitializePostLoad() {
    if (!m_contract) Subscribe(m_player, m_id);
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x1fe3a80
GameCore::AI::Control::Contract * Handle::operator->() {
    return get();
}

// Linux XP2 RVA 0x1fe48b0
bool Handle::operator==(const GameCore::AI::Control::Contract * rhs) const {
    return get() == rhs;
}

// Linux XP2 RVA 0x1fe48d0
bool Handle::operator!=(const GameCore::AI::Control::Contract * rhs) const {
    return get() != rhs;
}

// Linux XP2 RVA 0x1fe4900
const GameCore::AI::Control::Contract * Handle::operator->() const {
    return get();
}

} // namespace GameCore::AI::Control
