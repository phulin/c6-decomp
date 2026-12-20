#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/AutoplayEffects.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <iterator>

namespace GameCore::Player {

Manager::Manager() = default;

Manager::Manager(GameCore::PlayerTypes local_observer) : m_eLocalObserver(local_observer) {}

Manager::~Manager() = default;

// Linux XP2 RVA 0x2667930
GameCore::PlayerTypes Manager::GetLocalObserver() const {
    if (auto roster = boundRoster.lock(); roster && roster->view)
        return PlayerTypes(roster->view->local_observer);
    return m_eLocalObserver;
}

// Linux XP2 RVA 0x2667940
bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    const auto observer = GetLocalObserver();
    return observer == ePlayer || static_cast<int>(observer) == 1000;
}

// Linux XP2 RVA 0x2b52b80
void Manager::SetAsObserver(GameCore::PlayerTypes ePlayer, GameCore::Phase::Processor& processor,
                            const Simulation::AutoplayEffects& hooks) {
    const auto id = static_cast<std::int32_t>(ePlayer);
    if (id < 0 || id >= std::ssize(processor.players) || !processor.players[id].valid) return;
    if (processor.players[id].alive || !processor.players[id].human) return;
    if (hooks.config && static_cast<std::size_t>(id) < hooks.config->slots.size()) {
        hooks.config->EditPlayerConfiguration(static_cast<Simulation::Initialization::Hash>(id))
            .SetSlotStatus(4, hooks.config);
    }
    processor.slot_status[id] = 4;
    processor.players[id].human = false;
    if (hooks.config)
        Reporting::ConfigurationEvent::Send({0x6d134254, Utilities::MakeHash("SLOT_STATUS")},
                                            ePlayer, hooks.config->EditRootValues().values);
    if (hooks.control_changed) hooks.control_changed(id);
    processor.PlayerTypeChanged(id);
    if (processor.local_player == id) {
        constexpr std::int32_t observer_all = 1000;
        processor.SetLocalObserverTo(observer_all, hooks);
        InitializeLocalObserver(static_cast<GameCore::PlayerTypes>(observer_all));
    }
}

// Linux XP2 RVA 0x2b52d80
void Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    if (auto roster = boundRoster.lock(); roster && roster->view)
        roster->view->local_observer = int(ePlayer);
    else
        m_eLocalObserver = ePlayer;
}

// XP2 pending 0x2b52e00
const char * Manager::GetCivilizationName(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2b52e00: push   r15
    0x2b52e02: push   r14
    0x2b52e04: push   rbx
    0x2b52e05: mov    ebx,esi
    0x2b52e07: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2b52e0c: test   al,al
    0x2b52e0e: je     2b52e56
    0x2b52e10: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2b52e15: mov    rdi,rax
    0x2b52e18: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2b52e1d: mov    r14,rax
    0x2b52e20: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2b52e25: mov    r15,rax
    0x2b52e28: mov    rdi,r14
    0x2b52e2b: mov    esi,ebx
    0x2b52e2d: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b52e32: mov    rdi,rax
    0x2b52e35: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2b52e3a: mov    rdi,r15
    0x2b52e3d: mov    esi,eax
    0x2b52e3f: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2b52e44: test   rax,rax
    0x2b52e47: je     2b52e56
    0x2b52e49: mov    rdi,rax
    0x2b52e4c: pop    rbx
    0x2b52e4d: pop    r14
    0x2b52e4f: pop    r15
    0x2b52e51: jmp    1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b52e56: lea    rax,[rip+0x412fe7]        # 2f65e44 <Serialization::CurrentVersion+0xdc>
    0x2b52e5d: pop    rbx
    0x2b52e5e: pop    r14
    0x2b52e60: pop    r15
    0x2b52e62: ret
    */
    xp2::unimplemented(0x2b52e00);
}

// Linux XP2 RVA 0x2b537e0
Manager::PlayerComponentEntry::PlayerComponentEntry() = default;

// Linux XP2 RVA 0x2b53800
Manager::PlayerComponentEntry::~PlayerComponentEntry() = default;

// Linux XP2 RVA 0x2b54770
Manager::PlayerComponentEntry::PlayerComponentEntry(PlayerComponentEntry&&) noexcept = default;

// Linux XP2 RVA 0x2b549a0
Manager::PlayerComponentEntry::PlayerComponentEntry(const PlayerComponentEntry&) = default;

// Linux XP2 RVA 0x2b53860
Manager::AIPlayerComponentEntry::AIPlayerComponentEntry() = default;

// Linux XP2 RVA 0x2b53880
Manager::AIPlayerComponentEntry::~AIPlayerComponentEntry() = default;

// Linux XP2 RVA 0x2b54c30
Manager::AIPlayerComponentEntry::AIPlayerComponentEntry(AIPlayerComponentEntry&&) noexcept = default;

// Linux XP2 RVA 0x2b54e60
Manager::AIPlayerComponentEntry::AIPlayerComponentEntry(const AIPlayerComponentEntry&) = default;

} // namespace GameCore::Player
