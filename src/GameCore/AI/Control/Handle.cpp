#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"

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

// Linux XP2 RVA 0x1fe4c00
template<class T> const T* Handle::As() const {
    return static_cast<const T*>(get());
}

// Linux XP2 RVA 0x1fe5960
template<class T> T* Handle::As() {
    return static_cast<T*>(get());
}

template const UnitRequestContract* Handle::As<UnitRequestContract>() const;
template UnitRequestContract* Handle::As<UnitRequestContract>();

std::shared_ptr<Simulation::AICities::ContractOwner> Contract::shareOwnership() {
    if (auto existing = ownership.lock()) return existing;
    auto allocation = std::make_shared<Simulation::AICities::ContractOwner>(std::unique_ptr<Contract>(this));
    ownership = allocation;
    return allocation;
}

Handle::Handle(Simulation::Initialization::Initializer& game) : Handle() {
    players = game.player_view.storage;
}

Manager* Handle::control(PlayerTypes player, bool requireMapping) const {
    auto storage = players ? players->lock() : nullptr;
    const auto id = static_cast<int>(player);
    if (!storage || !storage->view || static_cast<unsigned>(id) >= storage->to_index.size()) return nullptr;
    auto& game = *storage->view;
    if (requireMapping && game.GetPlayerToIndex()[id] == -1) return nullptr;
    auto* instance = game.GameGetPlayer(id);
    return instance && instance->ai_control ? &instance->GetAiControlManager() : nullptr;
}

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

// Linux XP2 RVA 0x2018310
void Handle::Release() {
    // A factory handle predates player assignment. A player-bound handle
    // may only decrement a request still registered with that live control.
    bool valid = m_player == PlayerTypes{-1};
    if (valid && players) {
        auto storage = players->lock();
        valid = storage && storage->view;
    } else if (!valid) {
        auto* manager = control(m_player, true);
        valid = manager && manager->IsInitialized() && manager->CheckContract(m_id);
    }
    if (valid && m_contract && ownership->value && m_contract->RemoveHandle())
        delete ownership->value.release();
    ownership.reset();
    m_contract = nullptr;
    m_player = PlayerTypes{-1};
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x20183c0
Handle::Handle(Handle&& other) : Handle() {
    *this = std::move(other);
}

// Linux XP2 RVA 0x20183e0
GameCore::AI::Control::Handle & Handle::operator=(GameCore::AI::Control::Handle && rhs) {
    std::swap(m_contract, rhs.m_contract);
    std::swap(m_player, rhs.m_player);
    std::swap(m_id, rhs.m_id);
    players.swap(rhs.players);
    ownership.swap(rhs.ownership);
    return *this;
}

// Linux XP2 RVA 0x2018410
Handle::Handle(const Handle& other) : Handle() {
    players = other.players;
    m_player = other.m_player;
    m_id = other.m_id;
    Subscribe(other.ownership ? other.ownership->value.get() : nullptr);
}

// Linux XP2 RVA 0x2018430
void Handle::Subscribe(GameCore::AI::Control::Contract * contract) {
    Release();
    if (!contract) return;
    ownership = contract->shareOwnership();
    if (contract->instance && contract->instance->game)
        players = contract->instance->game->player_view.storage;
    contract->AddHandle();
    m_contract = contract;
    m_player = contract->GetPlayer();
    m_id = contract->GetId();
}

// Linux XP2 RVA 0x2018470
GameCore::AI::Control::Handle & Handle::operator=(const GameCore::AI::Control::Handle & rhs) {
    if (this != &rhs) {
        m_player = rhs.m_player;
        m_id = rhs.m_id;
        Subscribe(rhs.ownership ? rhs.ownership->value.get() : nullptr);
        players = rhs.players;
    }
    return *this;
}

// Linux XP2 RVA 0x20184a0
void Handle::InitializePostLoad() {
    if (!m_contract) Subscribe(m_player, m_id);
}

// Linux XP2 RVA 0x20184c0
void Handle::Subscribe(GameCore::PlayerTypes player, GameCore::IDType id) {
    Release();
    if (player != PlayerTypes{-1}) {
        auto* manager = control(player, false);
        if (auto* contract = manager ? manager->FindContract(id) : nullptr) {
            Subscribe(contract);
            return;
        }
    }
    m_player = player;
    m_id = id;
}

// Linux XP2 RVA 0x2018510
GameCore::AI::Control::Contract * Handle::get() {
    if (!m_contract && m_player != PlayerTypes{-1}) {
        auto* manager = control(m_player, false);
        Subscribe(manager ? manager->FindContract(m_id) : nullptr);
    }
    // A retired allocation must never resolve to a new request with the same ID.
    return ownership ? ownership->value.get() : nullptr;
}

// Linux XP2 RVA 0x2018550
const GameCore::AI::Control::Contract * Handle::get() const {
    return ownership ? ownership->value.get() : nullptr;
}

// XP2 pending 0x2018560
AutoVariableString Handle::toString() const {
    /* XP2 assembly
    0x2018560: push   r14
    0x2018562: push   rbx
    0x2018563: push   rax
    0x2018564: mov    r14,rsi
    0x2018567: mov    rbx,rdi
    0x201856a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x201856f: mov    esi,0x100
    0x2018574: mov    rdi,rbx
    0x2018577: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x201857c: mov    edx,DWORD PTR [r14+0x8]
    0x2018580: mov    ecx,DWORD PTR [r14+0xc]
    0x2018584: lea    rsi,[rip+0xde6709]        # 2dfec94 <typeinfo name for FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract>+0x54>
    0x201858b: xor    eax,eax
    0x201858d: mov    rdi,rbx
    0x2018590: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2018595: mov    rax,rbx
    0x2018598: add    rsp,0x8
    0x201859c: pop    rbx
    0x201859d: pop    r14
    0x201859f: ret
    0x20185a0: mov    r14,rax
    0x20185a3: mov    rdi,rbx
    0x20185a6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20185ab: mov    rdi,r14
    0x20185ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2018560);
}

// XP2 pending 0x26d1670
template<> const TechResearchContract* Handle::As<TechResearchContract>() const {
    /* XP2 assembly
    0x26d1670: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    xp2::unimplemented(0x26d1670);
}

// XP2 pending 0x26d1690
template<> const CivicResearchContract* Handle::As<CivicResearchContract>() const {
    /* XP2 assembly
    0x26d1690: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    xp2::unimplemented(0x26d1690);
}

// XP2 pending 0x26d16b0
template<> TechResearchContract* Handle::As<TechResearchContract>() {
    /* XP2 assembly
    0x26d16b0: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    xp2::unimplemented(0x26d16b0);
}

// XP2 pending 0x26d1760
template<> CivicResearchContract* Handle::As<CivicResearchContract>() {
    /* XP2 assembly
    0x26d1760: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    xp2::unimplemented(0x26d1760);
}

// XP2 pending 0x26e0200
template<> const PurchasePlotContract* Handle::As<PurchasePlotContract>() const {
    /* XP2 assembly
    0x26e0200: jmp    1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    */
    xp2::unimplemented(0x26e0200);
}

// XP2 pending 0x26e0210
template<> PurchasePlotContract* Handle::As<PurchasePlotContract>() {
    /* XP2 assembly
    0x26e0210: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    xp2::unimplemented(0x26e0210);
}

// XP2 pending 0x2702ed0
template<> DiplomaticActionContract* Handle::As<DiplomaticActionContract>() {
    /* XP2 assembly
    0x2702ed0: jmp    1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    */
    xp2::unimplemented(0x2702ed0);
}

} // namespace GameCore::AI::Control
