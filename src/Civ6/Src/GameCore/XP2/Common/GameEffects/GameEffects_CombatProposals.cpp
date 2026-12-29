#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_ProposedCombat.h"
#include "au/GameEffects/CombatProposals.cpp.h"

#include <algorithm>
#include <utility>

// Linux XP2 RVA 0x2328730
void GameEffects::CombatProposals::ForgetAllCombat() {
    GameEffects::ModifierObjectReferenceList objects(std::move(m_Objects));
    m_Handles.clear();
    m_Objects.clear();
    for (auto & object : objects)
        m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x2341590
GameCore::Message::Handle GameEffects::CombatProposals::WhenPlayerCombatProposed(
    GameCore::PlayerTypes ePlayer,
    std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func) {
    auto handle = m_PlayerCombatProposedSignals[ePlayer].Subscribe(func);
    for (auto it = m_PlayerCombatProposedSignals.begin(); it != m_PlayerCombatProposedSignals.end();) {
        if (it->second.GetSubscriptionCount() == 0)
            it = m_PlayerCombatProposedSignals.erase(it);
        else
            ++it;
    }
    return handle;
}

// Linux XP2 RVA 0x2343600
GameCore::Message::Handle GameEffects::CombatProposals::WhenUnitCombatProposed(
    GameCore::Player::ComponentID unitId,
    std::function<void (const std::shared_ptr<GameEffects::IModifierObject> &)> func) {
    auto handle = m_UnitCombatProposedSignals[unitId].Subscribe(func);
    for (auto it = m_UnitCombatProposedSignals.begin(); it != m_UnitCombatProposedSignals.end();) {
        if (it->second.GetSubscriptionCount() == 0)
            it = m_UnitCombatProposedSignals.erase(it);
        else
            ++it;
    }
    return handle;
}

// Linux XP2 RVA 0x23ca1a0
GameEffects::CombatProposals::CombatProposals(GameEffects::Instance & gameEffects)
    : m_GameEffects(gameEffects),
      m_Counter(0),
      m_CombatProposedEvent(),
      m_PlayerCombatProposedSignals(),
      m_UnitCombatProposedSignals(),
      m_PlayerCombatProposedRouterHandle(),
      m_UnitCombatProposedRouterHandle(),
      m_Handles(),
      m_Objects() {
    m_PlayerCombatProposedRouterHandle = m_CombatProposedEvent.Subscribe(
        // Linux XP2 RVA 0x2419690
        [this](const std::shared_ptr<GameEffects::IModifierObject> & object) {
            auto * interface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
            if (!interface) return;
            const auto * combat = interface->GetCombat();
            if (!combat) return;

            const auto attacker = combat->AttackingUnit
                ? combat->AttackingUnit->GetOwner()
                : combat->AttackingDistrict
                    ? combat->AttackingDistrict->GetOwner()
                    : static_cast<GameCore::PlayerTypes>(-1);
            const auto defender = combat->DefendingUnit
                ? combat->DefendingUnit->GetOwner()
                : combat->DefendingDistrict
                    ? combat->DefendingDistrict->GetOwner()
                    : static_cast<GameCore::PlayerTypes>(-1);

            if (static_cast<int>(attacker) != -1) {
                auto it = m_PlayerCombatProposedSignals.find(attacker);
                if (it != m_PlayerCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
            if (static_cast<int>(defender) != -1 && attacker != defender) {
                auto it = m_PlayerCombatProposedSignals.find(defender);
                if (it != m_PlayerCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
        });
    m_UnitCombatProposedRouterHandle = m_CombatProposedEvent.Subscribe(
        // Linux XP2 RVA 0x2419860
        [this](const std::shared_ptr<GameEffects::IModifierObject> & object) {
            auto * interface = object->QueryInterface<GameEffects::IProposedCombatInterface>();
            if (!interface) return;
            const auto * combat = interface->GetCombat();
            if (!combat) return;

            GameCore::Player::ComponentID attacker = combat->AttackingUnit
                ? GameCore::Player::ComponentID(combat->AttackingUnit->GetComponentID())
                : GameCore::Player::ComponentID();
            GameCore::Player::ComponentID defender = combat->DefendingUnit
                ? GameCore::Player::ComponentID(combat->DefendingUnit->GetComponentID())
                : GameCore::Player::ComponentID();

            if (attacker.IsValid()) {
                auto it = m_UnitCombatProposedSignals.find(attacker);
                if (it != m_UnitCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
            if (defender.IsValid() && attacker != defender) {
                auto it = m_UnitCombatProposedSignals.find(defender);
                if (it != m_UnitCombatProposedSignals.end())
                    it->second.Dispatch(object);
            }
        });
}

// Linux XP2 RVA 0x23ca3a0
GameEffects::CombatProposals::~CombatProposals() {
    m_PlayerCombatProposedRouterHandle.Unsubscribe();
    m_UnitCombatProposedRouterHandle.Unsubscribe();
    m_PlayerCombatProposedSignals.clear();
    m_UnitCombatProposedSignals.clear();
}

// Linux XP2 RVA 0x23ca480
GameEffects::CombatProposals::Handle GameEffects::CombatProposals::ProposeCombat(
    const GameEffects::ProposedCombat & combatToCopy) {
    GameEffects::ModifierObjectReference object;
    Handle handle = ++m_Counter;
    {
        GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> allocator;
        object = std::allocate_shared<GameEffects::Objects::ProposedCombat>(allocator, combatToCopy);
        object->SetInstanceId(handle);
        m_Handles.emplace_back(handle);
        m_Objects.emplace_back(object);
    }
    m_CombatProposedEvent.Dispatch(object);
    return handle;
}

// Linux XP2 RVA 0x23ca5d0
void GameEffects::CombatProposals::ForgetCombat(Handle handle) {
    GameEffects::ModifierObjectReference object;
    const auto count = m_Handles.size();
    for (size_t index = 0; index < count; ++index) {
        if (m_Handles[index] == handle) {
            object = m_Objects[index];
            m_Objects.erase(m_Objects.begin() + index);
        }
    }
    m_Handles.erase(std::remove(m_Handles.begin(), m_Handles.end(), handle), m_Handles.end());
    if (object)
        m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23ca7c0
GameEffects::ModifierReferenceList GameEffects::CombatProposals::GetModifiers(Handle handle) const {
    const auto count = m_Handles.size();
    for (size_t index = 0; index < count; ++index) {
        if (m_Handles[index] == handle)
            return m_GameEffects.GetModifierSystem().GetModifiersAffecting(m_Objects[index]);
    }
    GameEffects::ModifierReferenceList empty;
    return empty;
}

// Linux XP2 RVA 0x23ca8a0
const GameEffects::ProposedCombat * GameEffects::CombatProposals::GetCombatInfo(Handle handle) const {
    const auto count = m_Handles.size();
    for (size_t index = 0; index < count; ++index) {
        if (m_Handles[index] == handle) {
            const auto * interface = m_Objects[index]->QueryInterface<GameEffects::IProposedCombatInterface>();
            if (interface)
                return interface->GetCombat();
        }
    }
    return nullptr;
}
