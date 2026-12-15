#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/RecycledStream.hpp"
#include "Serialization/TradeGraphStream.hpp"

#include <algorithm>
#include <unordered_set>

namespace Serialization {

using ControllerSlots = GameCore::AI::Control::Manager::ControllerList;

// Linux XP2 RVA 0x2021970
OStream& operator<<(OStream& stream, const ControllerSlots& slots) {
    using Simulation::MessageStream::Write;
    auto& out = stream.bytes;
    Write(out, 0x10001u);
    Write(out, 16u);
    Write(out, slots.Capacity());
    Write(out, slots.size());
    for (const auto& controller : slots) {
        const auto id = controller.GetID();
        if (slots.Find(id) != &controller) throw std::invalid_argument("controller ID differs from slot");
        Write(out, slots.Slot(id));
        controller.Write(stream);
    }
    Write(out, slots.Generation());
    const auto free = slots.FreeIndices();
    Write(out, unsigned(free.size()));
    Write(out, slots.FirstFree());
    Write(out, free.empty() ? UINT32_MAX : free.back());
    for (auto index : free) Write(out, index);
    return stream;
}

// Linux XP2 RVA 0x2021720
IStream& operator>>(IStream& stream, ControllerSlots& slots) {
    using Simulation::RecycledStream::word;
    auto& in = stream.bytes;
    if (word(in) != 0x10001 || word(in) != 16)
        throw std::invalid_argument("unsupported XP2 controller container");
    const auto capacity = word(in);
    if (capacity > slots.limit || capacity % 8) throw std::invalid_argument("invalid controller capacity");
    if (capacity != slots.Capacity()) {
        slots.Destroy();
        slots.Reserve(capacity);
    }
    const auto count = word(in);
    if (count > capacity) throw std::invalid_argument("invalid controller count");
    std::vector<bool> used(capacity);
    for (unsigned i = 0; i < count; ++i) {
        const auto index = word(in);
        if (index >= capacity || used[index]) throw std::invalid_argument("invalid controller slot");
        used[index] = true;
        // Teardown removes by the stored ID. Do not publish a malformed ID
        // or an incomplete record into the live list.
        GameCore::AI::Control::Instance record;
        record.Read(stream);
        if (record.GetID() == UINT32_MAX || slots.Slot(record.GetID()) != index)
            throw std::invalid_argument("controller ID differs from slot");
        auto* controller = slots.AddAt(index);
        controller->id = record.id;
        controller->run_priority = record.run_priority;
        controller->recruit_priority = record.recruit_priority;
    }
    slots.Generation() = Simulation::RecycledStream::generation(in);
    slots.RestoreFreeIndices(Simulation::RecycledStream::links(in, used, count, slots.size()));
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201cf80
void Manager::Write(Serialization::OStream& stream) const {
    using Simulation::MessageStream::Write;
    if (!owner) throw std::logic_error("unbound AI control writer");
    auto& out = stream.bytes;
    Write(out, 2u);
    Simulation::Initialization::WritePlayerID(out, owner->GetID());
    Write(out, priority);
    stream << controllers;
    Write(out, has_out_of_turn_processing);
    Write(out, running_as_human);
    if (contracts.size() > INT32_MAX) throw std::length_error("too many AI contracts");
    Write(out, unsigned(contracts.size()));
    for (const auto& allocation : contracts) {
        const auto* contract = allocation->value.get();
        if (!contract) {
            Write(out, -1);
            continue;
        }
        Write(out, contract->m_contractType);
        contract->Write(stream);
    }
}

// Linux XP2 RVA 0x201d0c0
void Manager::Read(Serialization::IStream& stream) {
    using Simulation::MessageStream::Read;
    auto& in = stream.bytes;
    if (Simulation::RecycledStream::word(in) != 2)
        throw std::invalid_argument("unsupported XP2 AI control version");
    int id;
    Simulation::Initialization::ReadPlayerID(in, id);
    if (unsigned(id) >= 64) throw std::invalid_argument("invalid AI control player");
    auto& actor = Context::Globals::GetPlayer(PlayerTypes{id});
    if (!actor.game || actor.GetID() != id || (actor.ai_control && actor.ai_control != this) ||
        (owner && owner != &actor))
        throw std::invalid_argument("foreign AI control player");
    // A standalone load may reuse a manager while tree or city handles still
    // reference its old requests. Retire those allocations before restoring IDs.
    if (initialized || !contracts.empty()) Uninitialize();
    actor.ai_control = this;
    if (!actor.player_signals) actor.player_signals = std::make_unique<Player::Signals>();
    Initialize(&actor);
    InitArchive();
    Read(in, priority);
    if (priority < -1 || priority > 4) throw std::invalid_argument("invalid AI control priority");
    stream >> controllers;
    Read(in, has_out_of_turn_processing);
    Read(in, running_as_human);
    int count;
    Read(in, count);
    if (count < 0) throw std::invalid_argument("invalid AI contract count");
    std::unordered_set<unsigned> ids;
    for (int i = 0; i < count; ++i) {
        ContractType type;
        Read(in, type);
        if (type == ContractType{-1}) continue;
        auto* game = Context::Globals::GetGame();
        if (!game || !game->HasGlobalAi()) throw std::logic_error("missing AI control factory");
        auto& factory = game->GetGlobalAi().GetControlFactory();
        std::unique_ptr<Contract> contract(factory.CreateRawContract(type));
        if (!contract) throw std::invalid_argument("invalid AI contract type");
        contract->Read(stream);
        if (contract->GetPlayer() != PlayerTypes{id} || contract->GetId() == UINT32_MAX ||
            !ids.insert(contract->GetId()).second)
            throw std::invalid_argument("invalid AI contract identity");
        contract->instance = &actor;
        DirectlyAddContract(contract.release());
    }
    suppress_off_turn = actor.game->config.IsNetworkMultiplayer();
    initialized = true;
}

// Linux XP2 RVA 0x201dd70
void Manager::OnPlayerConnectionChange(PlayerTypes changed) {
    if (!owner || owner->GetID() != int(changed) || !owner->game->GetConfiguration(int(changed)).IsHuman()) return;
    for (const auto& allocation : contracts)
        if (auto* contract = allocation->value.get()) contract->CancelContract();
}

// Linux XP2 RVA 0x201dde0
void Manager::InitializePostLoad() {
    /* XP2 assembly
    0x201dde0: push   r15
    0x201dde2: push   r14
    0x201dde4: push   r12
    0x201dde6: push   rbx
    0x201dde7: sub    rsp,0x38
    0x201ddeb: mov    r14,rdi
    0x201ddee: mov    rdi,QWORD PTR [r14+0x98]
    0x201ddf5: test   rdi,rdi
    0x201ddf8: je     201e397
    0x201ddfe: lea    r15,[r14+0x1c0]
    0x201de05: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x201de0a: mov    rdx,QWORD PTR [rip+0x1b00497]        # 3b1e2a8 <GameCore::AI::CityManager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1b4e8b8>
    0x201de11: mov    rbx,rsp
    0x201de14: xor    ecx,ecx
    0x201de16: mov    rdi,rbx
    0x201de19: mov    rsi,rax
    0x201de1c: call   1e35a50 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CityManager&, void (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de21: mov    rdi,r15
    0x201de24: mov    rsi,rbx
    0x201de27: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201de2c: lea    r12,[r14+0x98]
    0x201de33: mov    rdi,rsp
    0x201de36: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201de3b: mov    rdi,QWORD PTR [r12]
    0x201de3f: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x201de44: test   al,al
    0x201de46: je     201de71
    0x201de48: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x201de4d: mov    rdx,QWORD PTR [rip+0x1af9a0c]        # 3b17860 <GameCore::Barbarian::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x12e7ee0>
    0x201de54: mov    rbx,rsp
    0x201de57: xor    ecx,ecx
    0x201de59: mov    rdi,rbx
    0x201de5c: mov    rsi,rax
    0x201de5f: call   1e89eb0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::Barbarian::Manager, GameCore::Barbarian::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::Barbarian::Manager&, void (GameCore::Barbarian::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de64: mov    rdi,r15
    0x201de67: mov    rsi,rbx
    0x201de6a: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201de6f: jmp    201dea5
    0x201de71: mov    rdi,QWORD PTR [r12]
    0x201de75: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x201de7a: test   al,al
    0x201de7c: je     201dead
    0x201de7e: call   1e42900 <GameCore::FreeCities::Manager::Edit()@plt>
    0x201de83: mov    rdx,QWORD PTR [rip+0x1aee6ee]        # 3b0c578 <GameCore::FreeCities::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x11be388>
    0x201de8a: mov    rbx,rsp
    0x201de8d: xor    ecx,ecx
    0x201de8f: mov    rdi,rbx
    0x201de92: mov    rsi,rax
    0x201de95: call   1f6a810 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::FreeCities::Manager, GameCore::FreeCities::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::FreeCities::Manager&, void (GameCore::FreeCities::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201de9a: mov    rdi,r15
    0x201de9d: mov    rsi,rbx
    0x201dea0: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dea5: mov    rdi,rsp
    0x201dea8: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dead: mov    rdi,QWORD PTR [r12]
    0x201deb1: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201deb6: mov    rdx,QWORD PTR [rip+0x1af7253]        # 3b15110 <GameCore::AI::BehaviorTree::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1430310>
    0x201debd: mov    rbx,rsp
    0x201dec0: xor    ecx,ecx
    0x201dec2: mov    rdi,rbx
    0x201dec5: mov    rsi,rax
    0x201dec8: call   1f936c0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201decd: mov    rdi,r15
    0x201ded0: mov    rsi,rbx
    0x201ded3: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201ded8: mov    rdi,rsp
    0x201dedb: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dee0: mov    rdi,QWORD PTR [r12]
    0x201dee4: call   1ec35a0 <GameCore::Player::Instance::EditUnitPlanning()@plt>
    0x201dee9: mov    rdx,QWORD PTR [rip+0x1aeedb8]        # 3b0cca8 <GameCore::AI::Planning::Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1953a28>
    0x201def0: mov    rbx,rsp
    0x201def3: xor    ecx,ecx
    0x201def5: mov    rdi,rbx
    0x201def8: mov    rsi,rax
    0x201defb: call   1e3d360 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Planning::Manager, GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Planning::Manager&, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df00: mov    rdi,r15
    0x201df03: mov    rsi,rbx
    0x201df06: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df0b: mov    rdi,rsp
    0x201df0e: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df13: mov    rdi,QWORD PTR [r12]
    0x201df17: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x201df1c: mov    rdx,QWORD PTR [rip+0x1b02985]        # 3b208a8 <GameCore::AI::Diplomatic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ac1948>
    0x201df23: mov    rbx,rsp
    0x201df26: xor    ecx,ecx
    0x201df28: mov    rdi,rbx
    0x201df2b: mov    rsi,rax
    0x201df2e: call   1ec6420 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Diplomatic, GameCore::AI::Diplomatic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Diplomatic&, void (GameCore::AI::Diplomatic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df33: mov    rdi,r15
    0x201df36: mov    rsi,rbx
    0x201df39: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df3e: mov    rdi,rsp
    0x201df41: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df46: mov    rdi,QWORD PTR [r12]
    0x201df4a: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x201df4f: mov    rdx,QWORD PTR [rip+0x1af716a]        # 3b150c0 <GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19a1730>
    0x201df56: mov    rbx,rsp
    0x201df59: xor    ecx,ecx
    0x201df5b: mov    rdi,rbx
    0x201df5e: mov    rsi,rax
    0x201df61: call   1ea2dc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious&, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df66: mov    rdi,r15
    0x201df69: mov    rsi,rbx
    0x201df6c: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201df71: mov    rdi,rsp
    0x201df74: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201df79: mov    rdi,QWORD PTR [r12]
    0x201df7d: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x201df82: mov    rdx,QWORD PTR [rip+0x1b00707]        # 3b1e690 <GameCore::AI::Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19737e0>
    0x201df89: mov    rbx,rsp
    0x201df8c: xor    ecx,ecx
    0x201df8e: mov    rdi,rbx
    0x201df91: mov    rsi,rax
    0x201df94: call   1f74320 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Targets&, void (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201df99: mov    rdi,r15
    0x201df9c: mov    rsi,rbx
    0x201df9f: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dfa4: mov    rdi,rsp
    0x201dfa7: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dfac: mov    rdi,QWORD PTR [r12]
    0x201dfb0: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x201dfb5: mov    rdx,QWORD PTR [rip+0x1af35a4]        # 3b11560 <GameCore::AI::GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19efdc0>
    0x201dfbc: mov    rbx,rsp
    0x201dfbf: xor    ecx,ecx
    0x201dfc1: mov    rdi,rbx
    0x201dfc4: mov    rsi,rax
    0x201dfc7: call   1ee33e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::GrandStrategic, GameCore::AI::GrandStrategic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::GrandStrategic&, void (GameCore::AI::GrandStrategic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201dfcc: mov    rdi,r15
    0x201dfcf: mov    rsi,rbx
    0x201dfd2: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201dfd7: mov    rdi,rsp
    0x201dfda: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201dfdf: mov    rdi,QWORD PTR [r12]
    0x201dfe3: call   1e8f930 <GameCore::AI::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x201dfe8: mov    rdx,QWORD PTR [rip+0x1af6ea9]        # 3b14e98 <GameCore::AI::Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19fdd78>
    0x201dfef: mov    rbx,rsp
    0x201dff2: xor    ecx,ecx
    0x201dff4: mov    rdi,rbx
    0x201dff7: mov    rsi,rax
    0x201dffa: call   1fb0dc0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::Governors, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Governors&, void (GameCore::AI::Governors::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201dfff: mov    rdi,r15
    0x201e002: mov    rsi,rbx
    0x201e005: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e00a: mov    rdi,rsp
    0x201e00d: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e012: mov    rdi,QWORD PTR [r12]
    0x201e016: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x201e01b: mov    rdx,QWORD PTR [rip+0x1b015e6]        # 3b1f608 <GameCore::AI::Research::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1999b98>
    0x201e022: mov    rbx,rsp
    0x201e025: xor    ecx,ecx
    0x201e027: mov    rdi,rbx
    0x201e02a: mov    rsi,rax
    0x201e02d: call   1f20630 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::Research, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Research&, void (GameCore::AI::Research::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e032: mov    rdi,r15
    0x201e035: mov    rsi,rbx
    0x201e038: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e03d: mov    rdi,rsp
    0x201e040: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e045: mov    rdi,QWORD PTR [r12]
    0x201e049: call   1f3b350 <GameCore::Player::Instance::GetEconomicAI()@plt>
    0x201e04e: mov    rdx,QWORD PTR [rip+0x1aefc0b]        # 3b0dc60 <GameCore::AI::Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a681d0>
    0x201e055: mov    rbx,rsp
    0x201e058: xor    ecx,ecx
    0x201e05a: mov    rdi,rbx
    0x201e05d: mov    rsi,rax
    0x201e060: call   1f64960 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Economic, GameCore::AI::Economic, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Economic&, void (GameCore::AI::Economic::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e065: mov    rdi,r15
    0x201e068: mov    rsi,rbx
    0x201e06b: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e070: mov    rdi,rsp
    0x201e073: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e078: mov    rdi,QWORD PTR [r12]
    0x201e07c: call   1e48680 <GameCore::Player::Instance::GetEspionageAI()@plt>
    0x201e081: mov    rdx,QWORD PTR [rip+0x1afce88]        # 3b1af10 <GameCore::AI::Espionage::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1a68ed0>
    0x201e088: mov    rbx,rsp
    0x201e08b: xor    ecx,ecx
    0x201e08d: mov    rdi,rbx
    0x201e090: mov    rsi,rax
    0x201e093: call   1e3b4e0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Espionage, GameCore::AI::Espionage, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Espionage&, void (GameCore::AI::Espionage::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e098: mov    rdi,r15
    0x201e09b: mov    rsi,rbx
    0x201e09e: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e0a3: mov    rdi,rsp
    0x201e0a6: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e0ab: mov    rdi,QWORD PTR [r12]
    0x201e0af: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e0b4: mov    rdx,QWORD PTR [rip+0x1af6f65]        # 3b15020 <GameCore::AI::Homeland::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19dfdf0>
    0x201e0bb: mov    rbx,rsp
    0x201e0be: xor    ecx,ecx
    0x201e0c0: mov    rdi,rbx
    0x201e0c3: mov    rsi,rax
    0x201e0c6: call   1f580b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e0cb: mov    rdi,r15
    0x201e0ce: mov    rsi,rbx
    0x201e0d1: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e0d6: mov    rdi,rsp
    0x201e0d9: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e0de: mov    rdi,QWORD PTR [r12]
    0x201e0e2: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x201e0e7: mov    rdx,QWORD PTR [rip+0x1af4f1a]        # 3b13008 <GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ae4088>
    0x201e0ee: mov    rbx,rsp
    0x201e0f1: xor    ecx,ecx
    0x201e0f3: mov    rdi,rbx
    0x201e0f6: mov    rsi,rax
    0x201e0f9: call   1e3bea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi&, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e0fe: mov    rdi,r15
    0x201e101: mov    rsi,rbx
    0x201e104: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e109: mov    rdi,rsp
    0x201e10c: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e111: mov    rdi,QWORD PTR [r12]
    0x201e115: call   1e126b0 <GameCore::Player::Instance::GetMilitaryAI()@plt>
    0x201e11a: mov    rdx,QWORD PTR [rip+0x1b02837]        # 3b20958 <GameCore::AI::Military::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19d6c58>
    0x201e121: mov    rbx,rsp
    0x201e124: xor    ecx,ecx
    0x201e126: mov    rdi,rbx
    0x201e129: mov    rsi,rax
    0x201e12c: call   1e9f8d0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Military, GameCore::AI::Military, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Military&, void (GameCore::AI::Military::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e131: mov    rdi,r15
    0x201e134: mov    rsi,rbx
    0x201e137: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e13c: mov    rdi,rsp
    0x201e13f: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e144: mov    rdi,QWORD PTR [r12]
    0x201e148: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e14d: mov    rdx,QWORD PTR [rip+0x1afb6b4]        # 3b19808 <GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19838c8>
    0x201e154: mov    rbx,rsp
    0x201e157: xor    ecx,ecx
    0x201e159: mov    rdi,rbx
    0x201e15c: mov    rsi,rax
    0x201e15f: call   1f5f970 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x201e164: mov    rdi,r15
    0x201e167: mov    rsi,rbx
    0x201e16a: call   1e7a430 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>&&)@plt>
    0x201e16f: mov    rdi,rsp
    0x201e172: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e177: lea    r15,[r14+0x1d8]
    0x201e17e: mov    rdi,QWORD PTR [r14+0x98]
    0x201e185: call   1f84000 <GameCore::Player::Instance::EditTargets()@plt>
    0x201e18a: mov    rdx,QWORD PTR [rip+0x1af8787]        # 3b16918 <GameCore::AI::Targets::DoTurn(GameCore::AI::Control::ControlPriority)+0x196b9f8>
    0x201e191: mov    rbx,rsp
    0x201e194: xor    ecx,ecx
    0x201e196: mov    rdi,rbx
    0x201e199: mov    rsi,rax
    0x201e19c: call   1eed350 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Targets, GameCore::AI::Targets, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Targets&, bool (GameCore::AI::Targets::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e1a1: mov    rdi,r15
    0x201e1a4: mov    rsi,rbx
    0x201e1a7: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e1ac: mov    rdi,rsp
    0x201e1af: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e1b4: mov    rdi,QWORD PTR [r12]
    0x201e1b8: call   1ed8c40 <GameCore::Player::Instance::GetCityManager()@plt>
    0x201e1bd: mov    rdx,QWORD PTR [rip+0x1affaf4]        # 3b1dcb8 <GameCore::AI::CityManager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1b4e228>
    0x201e1c4: mov    rbx,rsp
    0x201e1c7: xor    ecx,ecx
    0x201e1c9: mov    rdi,rbx
    0x201e1cc: mov    rsi,rax
    0x201e1cf: call   1e21c30 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::CityManager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::CityManager&, bool (GameCore::AI::CityManager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e1d4: mov    rdi,r15
    0x201e1d7: mov    rsi,rbx
    0x201e1da: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e1df: mov    rdi,rsp
    0x201e1e2: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e1e7: mov    rdi,QWORD PTR [r12]
    0x201e1eb: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201e1f0: mov    rdx,QWORD PTR [rip+0x1aede41]        # 3b0c038 <GameCore::AI::BehaviorTree::Manager::DoTurn(GameCore::AI::Control::ControlPriority)+0x1427198>
    0x201e1f7: mov    rbx,rsp
    0x201e1fa: xor    ecx,ecx
    0x201e1fc: mov    rdi,rbx
    0x201e1ff: mov    rsi,rax
    0x201e202: call   1fa7260 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, bool (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e207: mov    rdi,r15
    0x201e20a: mov    rsi,rbx
    0x201e20d: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e212: mov    rdi,rsp
    0x201e215: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e21a: mov    rdi,QWORD PTR [r12]
    0x201e21e: call   1e21140 <GameCore::Player::Instance::GetReligiousAI()@plt>
    0x201e223: mov    rdx,QWORD PTR [rip+0x1aeb136]        # 3b09360 <GameCore::AI::Religious::DoTurn(GameCore::AI::Control::ControlPriority)+0x1995480>
    0x201e22a: mov    rbx,rsp
    0x201e22d: xor    ecx,ecx
    0x201e22f: mov    rdi,rbx
    0x201e232: mov    rsi,rax
    0x201e235: call   1f9ee30 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious&, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e23a: mov    rdi,r15
    0x201e23d: mov    rsi,rbx
    0x201e240: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e245: mov    rdi,rsp
    0x201e248: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e24d: mov    rdi,QWORD PTR [r12]
    0x201e251: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e256: mov    rdx,QWORD PTR [rip+0x1af90ab]        # 3b17308 <GameCore::AI::Homeland::DoTurn(GameCore::AI::Control::ControlPriority)+0x19e1fd8>
    0x201e25d: mov    rbx,rsp
    0x201e260: xor    ecx,ecx
    0x201e262: mov    rdi,rbx
    0x201e265: mov    rsi,rax
    0x201e268: call   1e430a0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, bool (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e26d: mov    rdi,r15
    0x201e270: mov    rsi,rbx
    0x201e273: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e278: mov    rdi,rsp
    0x201e27b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e280: mov    rdi,QWORD PTR [r12]
    0x201e284: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e289: mov    rdx,QWORD PTR [rip+0x1b019e8]        # 3b1fc78 <GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority)+0x1989d18>
    0x201e290: mov    rbx,rsp
    0x201e293: xor    ecx,ecx
    0x201e295: mov    rdi,rbx
    0x201e298: mov    rsi,rax
    0x201e29b: call   1f340c0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e2a0: mov    rdi,r15
    0x201e2a3: mov    rsi,rbx
    0x201e2a6: call   1f46f40 <Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e2ab: mov    rdi,rsp
    0x201e2ae: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e2b3: lea    r15,[r14+0x1f0]
    0x201e2ba: mov    rdi,QWORD PTR [r14+0x98]
    0x201e2c1: call   1e47de0 <GameCore::Player::Instance::GetHomelandAI()@plt>
    0x201e2c6: mov    rdx,QWORD PTR [rip+0x1b00f53]        # 3b1f220 <GameCore::AI::Homeland::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x19e9e90>
    0x201e2cd: mov    rbx,rsp
    0x201e2d0: xor    ecx,ecx
    0x201e2d2: mov    rdi,rbx
    0x201e2d5: mov    rsi,rax
    0x201e2d8: call   1f0fac0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Homeland, GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland&, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e2dd: mov    rdi,r15
    0x201e2e0: mov    rsi,rbx
    0x201e2e3: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e2e8: mov    rdi,rsp
    0x201e2eb: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e2f0: mov    rdi,QWORD PTR [r12]
    0x201e2f4: call   1e2fed0 <GameCore::Player::Instance::GetTacticalAI()@plt>
    0x201e2f9: mov    rdx,QWORD PTR [rip+0x1afa308]        # 3b18608 <GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x1982678>
    0x201e300: mov    rbx,rsp
    0x201e303: xor    ecx,ecx
    0x201e305: mov    rdi,rbx
    0x201e308: mov    rsi,rax
    0x201e30b: call   1fb8180 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical&, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e310: mov    rdi,r15
    0x201e313: mov    rsi,rbx
    0x201e316: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e31b: mov    rdi,rsp
    0x201e31e: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e323: mov    rdi,QWORD PTR [r12]
    0x201e327: call   1e762e0 <GameCore::Player::Instance::GetBehaviorTreeManager()@plt>
    0x201e32c: mov    rdx,QWORD PTR [rip+0x1af52fd]        # 3b13630 <GameCore::AI::BehaviorTree::Manager::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x142e290>
    0x201e333: mov    rbx,rsp
    0x201e336: xor    ecx,ecx
    0x201e338: mov    rdi,rbx
    0x201e33b: mov    rsi,rax
    0x201e33e: call   1ece7b0 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x201e343: mov    rdi,r15
    0x201e346: mov    rsi,rbx
    0x201e349: call   1f44800 <Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1u, 0u> >::push_back(std::__1::function<void (GameCore::AI::Control::ControlPriority)>&&)@plt>
    0x201e34e: mov    rdi,rsp
    0x201e351: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e356: add    r14,0x178
    0x201e35d: mov    rdi,r14
    0x201e360: call   1e036d0 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x201e365: mov    rbx,rax
    0x201e368: mov    rdi,r14
    0x201e36b: call   1f2dc90 <Types::Vector<GameCore::AI::Control::Contract*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x201e370: mov    r14,rax
    0x201e373: cmp    rbx,r14
    0x201e376: je     201e397
    0x201e378: nop    DWORD PTR [rax+rax*1+0x0]
    0x201e380: mov    rdi,QWORD PTR [rbx]
    0x201e383: test   rdi,rdi
    0x201e386: je     201e38e
    0x201e388: mov    rax,QWORD PTR [rdi]
    0x201e38b: call   QWORD PTR [rax+0x10]
    0x201e38e: add    rbx,0x8
    0x201e392: cmp    r14,rbx
    0x201e395: jne    201e380
    0x201e397: add    rsp,0x38
    0x201e39b: pop    rbx
    0x201e39c: pop    r12
    0x201e39e: pop    r14
    0x201e3a0: pop    r15
    0x201e3a2: ret
    0x201e3a3: jmp    201e3f7
    0x201e3a5: jmp    201e3f7
    0x201e3a7: jmp    201e3ab
    0x201e3a9: jmp    201e3ab
    0x201e3ab: mov    rbx,rax
    0x201e3ae: mov    rdi,rsp
    0x201e3b1: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e3b6: mov    rdi,rbx
    0x201e3b9: call   1f76d40 <_Unwind_Resume@plt>
    0x201e3be: jmp    201e3c8
    0x201e3c0: jmp    201e3c8
    0x201e3c2: jmp    201e3c8
    0x201e3c4: jmp    201e3c8
    0x201e3c6: jmp    201e3c8
    0x201e3c8: mov    rbx,rax
    0x201e3cb: mov    rdi,rsp
    0x201e3ce: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x201e3d3: mov    rdi,rbx
    0x201e3d6: call   1f76d40 <_Unwind_Resume@plt>
    0x201e3db: jmp    201e3f7
    0x201e3dd: jmp    201e3f7
    0x201e3df: jmp    201e3f7
    0x201e3e1: jmp    201e3f7
    0x201e3e3: jmp    201e3f7
    0x201e3e5: jmp    201e3f7
    0x201e3e7: jmp    201e3f7
    0x201e3e9: jmp    201e3f7
    0x201e3eb: jmp    201e3f7
    0x201e3ed: jmp    201e3f7
    0x201e3ef: jmp    201e3f7
    0x201e3f1: jmp    201e3f7
    0x201e3f3: jmp    201e3f7
    0x201e3f5: jmp    201e3f7
    0x201e3f7: mov    rbx,rax
    0x201e3fa: mov    rdi,rsp
    0x201e3fd: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x201e402: mov    rdi,rbx
    0x201e405: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!owner) return;
    // City, tribe, tree, and unit managers already register their activation
    // and poll slots on attachment. Preserve host slots across repeated loads.
    if (owner->ai_control == this && owner->behavior_trees && owner->behavior_trees->GetOwner() == owner)
        owner->behavior_trees->bindTurns(true);
    for (const auto& allocation : contracts)
        if (auto* contract = allocation->value.get()) contract->InitializePostLoad();
}

} // namespace GameCore::AI::Control
