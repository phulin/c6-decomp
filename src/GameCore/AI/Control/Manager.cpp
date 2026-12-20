#include "Serialization/AIRecordStream.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/UnitAiTurns.hpp"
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
        stream << controller;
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
        stream >> record;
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
        stream << *contract;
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
        stream >> *contract;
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

void Manager::clearTurns() {
    turn_cache.reset();
    listeners.clear();
    update.clear();
    finish.clear();
}

// Linux XP2 RVA 0x201dde0
void Manager::InitializePostLoad() {
    if (!owner) return;
    const auto* world = owner->game;
    const auto* slot = world && unsigned(owner->GetID()) < 64 ? &world->config.GetPlayerConfiguration(owner->GetID()) : nullptr;
    const bool autonomous = owner->ai_control == this && slot && !slot->IsHuman() &&
        (slot->IsMinor() || slot->level == Simulation::Initialization::barbarian || owner->IsFreeCities(world->config));
    if (turn_cache || autonomous) clearTurns();
    if (autonomous) {
        players = world->player_view.storage;
        turn_cache = std::make_shared<int>();
        // Player storage can outlive the game view. Hold neither the player
        // nor any component alive just because a slot was copied.
        const auto active = [current = std::weak_ptr<void>(turn_cache), storage = players, this]() -> Player::Instance* {
            auto view = storage.lock();
            if (current.expired() || !view || !view->view || !owner || owner->ai_control != this) return nullptr;
            return owner;
        };
        const auto activate = [&](auto resolve) {
            if (!resolve(*owner)) return;
            listeners.emplace_back(Listener{[active, resolve](int priority, bool first, Random& gameplay) {
                auto* player = active();
                if (!player) return;
                auto* ai = resolve(*player);
                if (!ai) return;
                if constexpr (requires { ai->DoTurnActivate(priority, first, gameplay); })
                    ai->DoTurnActivate(priority, first, gameplay);
                else if constexpr (std::is_same_v<decltype(ai), Targets*>)
                    ai->DoTurnActivate(ControlPriority{priority}, first, *player, *ai->sites_, *ai->strength_);
                else
                    ai->DoTurnActivate(ControlPriority{priority}, first);
            }});
        };
        const auto poll = [&](auto resolve) {
            if (!resolve(*owner)) return;
            update.emplace_back([active, resolve](int priority) {
                auto* player = active();
                auto* ai = player ? resolve(*player) : nullptr;
                if (!ai) return true;
                if constexpr (std::is_same_v<decltype(ai), CityManager*>) return ai->DoTurn(priority);
                else return ai->DoTurn(ControlPriority{priority});
            });
        };
        const auto city = [](Player::Instance& player) {
            auto* ai = player.GetCityManager();
            return ai && ai->m_pkPlayer == &player && ai->IsInitialized() ? ai : nullptr;
        };
        const auto targets = [](Player::Instance& player) {
            auto* ai = player.EditTargets();
            return ai && ai->boundTo(player) ? ai : nullptr;
        };
        const auto bound = [](auto member) {
            return [member](Player::Instance& player) {
                auto* ai = player.*member;
                return ai && ai->boundTo(player) ? ai : nullptr;
            };
        };

        // 0x1c0. The two game components occupy the same optional position.
        activate(city);
        const auto npc = [](auto edit) {
            return [edit](Player::Instance& player) {
                auto* registry = player.game->components;
                auto* manager = registry ? edit(*registry) : nullptr;
                auto* actor = manager ? manager->player : nullptr;
                return actor && actor->id == player.GetID() && (!actor->live || actor->live == &player) ? manager : nullptr;
            };
        };
        if (slot->level == Simulation::Initialization::barbarian)
            activate(npc(&Barbarian::Manager::Edit));
        else if (owner->IsFreeCities(world->config))
            activate(npc(&FreeCities::Manager::Edit));

        const auto tree = [](Player::Instance& p) {
            auto* manager = p.behavior_trees;
            return manager && manager->GetOwner() == &p && manager->connection ? manager : nullptr;
        };
        activate(tree);
        activate([](Player::Instance& p) {
            return p.unit_planning && p.unit_planning->IsInitialized() ? p.unit_planning : nullptr;
        });
        activate([](Player::Instance& p) {
            return p.m_pkDiplomaticAi && p.m_pkDiplomaticAi->GetPlayer() == &p ? p.m_pkDiplomaticAi : nullptr;
        });

        // 0x1d8. All receivers poll even if an earlier one asks for a retry.
        poll(targets);
        poll(city);
        poll(tree);

        // Movement and religion own weak registrations on the player. Copy
        // their slots in XP2 order, irrespective of component read order.
        const auto unit = [&]<class T>() {
            using Turns = Simulation::UnitAiTurns<T>;
            if (!owner->player_signals) return;
            for (const auto& fn : owner->GetSignals().do_turn) {
                const auto* slot = fn.template target<typename Turns::Poll>();
                if (!slot || !slot->active()) continue;
                // A copied control callback is only valid until the next
                // cache rebuild, even if the receiver stays registered.
                auto cached = *slot;
                cached.control = std::shared_ptr<Manager>(turn_cache, this);
                listeners.emplace_back(Listener{typename Turns::Activate{cached}});
                update.emplace_back(cached);
                if constexpr (!std::is_same_v<T, Religious>) finish.emplace_back(typename Turns::Finish{cached});
                break;
            }
        };
        unit.template operator()<Religious>();
        activate(targets);
        activate(bound(&Player::Instance::grand_strategic_ai));
        activate([](Player::Instance& p) {
            auto* ai = Governors::Find(p);
            return ai && ai->boundTo(p) ? ai : nullptr;
        });
        activate([](Player::Instance& p) {
            auto* ai = p.research_ai;
            return ai && ai->IsInitialized() && int(ai->GetOwner()) == p.GetID() ? ai : nullptr;
        });
        activate([city](Player::Instance& p) {
            auto* manager = city(p);
            return manager && manager->economy.IsInitialized() ? &manager->economy : nullptr;
        });
        activate([](Player::Instance& p) -> Espionage* {
            auto* game = Context::Globals::GetGame();
            if (!game || !game->HasGlobalAi() || game->GetGlobalAi().GetEspionageManager().empty()) return nullptr;
            auto& ai = p.GetEspionageAI();
            return int(ai.GetOwner()) == p.GetID() ? &ai : nullptr;
        });
        unit.template operator()<Homeland>();
        activate(bound(&Player::Instance::culture_ai));
        activate([](Player::Instance& p) {
            // Military::bind also supports detached operation queries.
            // Only the initialized participant has the matching archive.
            auto* ai = p.military_ai;
            const Player::ComponentID id{PlayerTypes{p.GetID()}, 0, Player::ComponentID::AI_MILITARY};
            return ai && ai->boundTo(p) && ai->archive().GetID() == id.GetBits() ? ai : nullptr;
        });
        unit.template operator()<Tactical>();
        // 0x1f0. End-of-priority tree actions follow both movement receivers.
        if (tree(*owner)) finish.emplace_back([active, tree](int priority) {
            auto* player = active();
            if (auto* ai = player ? tree(*player) : nullptr) ai->DoTurnEnd(ControlPriority{priority});
        });
    } else if (owner->ai_control == this && owner->behavior_trees && owner->behavior_trees->GetOwner() == owner) {
        owner->behavior_trees->bindTurns(true);
    }
    for (const auto& allocation : contracts)
        if (auto* contract = allocation->value.get()) contract->InitializePostLoad();
}

} // namespace GameCore::AI::Control

namespace Serialization {

// Linux XP2 RVA 0x2018210
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Contract& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2018230
IStream& operator>>(IStream& stream, GameCore::AI::Control::Contract& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x201cde0
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201ce50
IStream& operator>>(IStream& stream, GameCore::AI::Control::Instance& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x201cf60
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Manager& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x201d0a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Manager& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization
