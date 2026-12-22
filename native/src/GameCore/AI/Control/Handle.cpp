#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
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
    m_player = PlayerTypes::NO_PLAYER;
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x20183c0
Handle::Handle(GameCore::AI::Control::Handle && other)
    : m_contract(nullptr), m_player(PlayerTypes::NO_PLAYER), m_id(UINT32_MAX) {
    *this = std::move(other);
}

// Linux XP2 RVA 0x20184a0
void Handle::InitializePostLoad() {
    if (!m_contract) Subscribe(m_player, m_id);
}

// Linux XP2 RVA 0x2018310
void Handle::Release() {
    bool alreadyDeleted = !Player::Manager::HasInstance();
    if (m_player != PlayerTypes::NO_PLAYER) {
        if (alreadyDeleted || !Player::Manager::GetInstance().IsValid(m_player)) {
            alreadyDeleted = true;
        }
    }
    if (m_player != PlayerTypes::NO_PLAYER && !alreadyDeleted) {
        const Manager& controlManager = Context::Globals::GetPlayer(m_player).GetAiControlManager();
        alreadyDeleted = !controlManager.IsInitialized() || !controlManager.CheckContract(m_id);
    }
    if (!alreadyDeleted && m_contract && m_contract->RemoveHandle()) {
        delete m_contract;
        m_contract = nullptr;
    }
    m_contract = nullptr;
    m_player = PlayerTypes::NO_PLAYER;
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x2018430
void Handle::Subscribe(Contract* contract) {
    Release();
    if (contract) {
        contract->AddHandle();
        m_contract = contract;
        m_player = contract->GetPlayer();
        m_id = contract->GetId();
    }
}

// Linux XP2 RVA 0x20184c0
void Handle::Subscribe(PlayerTypes player, IDType id) {
    Release();
    if (player != PlayerTypes::NO_PLAYER) {
        if (auto* contract = Context::Globals::GetPlayer(player).GetAiControlManager().FindContract(id)) {
            Subscribe(contract);
            return;
        }
    }
    m_player = player;
    m_id = id;
}

// Linux XP2 RVA 0x2018510
Contract* Handle::get() {
    if (!m_contract && m_player != PlayerTypes::NO_PLAYER) {
        Subscribe(Context::Globals::GetPlayer(m_player).GetAiControlManager().FindContract(m_id));
    }
    return m_contract;
}

// Linux XP2 RVA 0x1fe3a80
GameCore::AI::Control::Contract * Handle::operator->() {
    return get();
}

// Linux XP2 RVA 0x1fe48b0
bool Handle::operator==(const GameCore::AI::Control::Contract * rhs) const {
    return m_contract == rhs;
}

// Linux XP2 RVA 0x1fe48d0
bool Handle::operator!=(const GameCore::AI::Control::Contract * rhs) const {
    return m_contract != rhs;
}

// Linux XP2 RVA 0x1fe4900
const GameCore::AI::Control::Contract * Handle::operator->() const {
    return get();
}

// Linux XP2 RVA 0x2018550
const GameCore::AI::Control::Contract * Handle::get() const {
    return m_contract;
}

// Linux XP2 RVA 0x2018410
Handle::Handle(const GameCore::AI::Control::Handle & other)
    : m_contract(nullptr), m_player(other.m_player), m_id(other.m_id) {
    Subscribe(other.m_contract);
}

// Linux XP2 RVA 0x20183e0
GameCore::AI::Control::Handle & Handle::operator=(GameCore::AI::Control::Handle && rhs) {
    std::swap(m_contract, rhs.m_contract);
    std::swap(m_player, rhs.m_player);
    std::swap(m_id, rhs.m_id);
    return *this;
}

// Linux XP2 RVA 0x2018470
GameCore::AI::Control::Handle & Handle::operator=(const GameCore::AI::Control::Handle & rhs) {
    if (this != &rhs) {
        m_player = rhs.m_player;
        m_id = rhs.m_id;
        Subscribe(rhs.m_contract);
    }
    return *this;
}

} // namespace GameCore::AI::Control
