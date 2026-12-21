#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Player/Manager.hpp"
#include "String/Buffer.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "String/BasicT.inl"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c682c0
uint Instance::GetID() const { return m_id; }

// Linux XP2 RVA 0x206f470
PlayerTypes Instance::GetPlayer1() const { return m_ePlayer1; }

// Linux XP2 RVA 0x206f480
PlayerTypes Instance::GetPlayer2() const { return m_ePlayer2; }

// Linux XP2 RVA 0x206f070
const ItemArray& Instance::GetItems() const { return m_Items; }

// Linux XP2 RVA 0x2ca9930
ItemArray& Instance::EditItems() { return m_Items; }

// Linux XP2 RVA 0x206f800
void Instance::SetIsDemand(bool demand) { m_bIsDemand = demand; }

// Linux XP2 RVA 0x206f7d0
bool Instance::IsDemand() const { return m_bIsDemand; }

// Linux XP2 RVA 0x206f810
void Instance::SetIsGift(bool gift) { m_bIsGift = gift; }

// Linux XP2 RVA 0x206f820
bool Instance::IsGift() const { return m_bIsGift; }

// Linux XP2 RVA 0x2c69e80
void Instance::SetID(uint uiID) { m_id = uiID; }

// Linux XP2 RVA 0x2c67ee0
Instance::Instance()
    : m_id(0), m_ePlayer1(PlayerTypes::NO_PLAYER), m_ePlayer2(PlayerTypes::NO_PLAYER),
      m_bEnacted(false), m_bIsDemand(false), m_bIsGift(false) {}

// Linux XP2 RVA 0x2c67f10
Instance::Instance(const Instance& rhs) { *this = rhs; }

// Linux XP2 RVA 0x2c67f50
Instance& Instance::operator=(const Instance& rhs) {
    if (&rhs == this) return *this;
    ClearItems();
    m_id = rhs.m_id;
    m_ePlayer1 = rhs.m_ePlayer1;
    m_ePlayer2 = rhs.m_ePlayer2;
    m_bIsDemand = rhs.m_bIsDemand;
    m_bIsGift = rhs.m_bIsGift;
    m_bEnacted = rhs.m_bEnacted;
    for (const auto& item : rhs.m_Items) {
        auto copy = Manager::CreateDealItem(static_cast<Item::Types>(item->GetType()));
        *copy = *item;
        AddItem(copy);
    }
    return *this;
}

// Linux XP2 RVA 0x2c682d0
PlayerTypes Instance::GetOtherPlayer(PlayerTypes ePlayer) const { return m_ePlayer1 == ePlayer ? m_ePlayer2 : m_ePlayer1; }

// Linux XP2 RVA 0x2c67ec0
Item::Instance* Instance::AddItem(ItemRef& rItem) { return rItem ? AddItem(rItem.release()) : nullptr; }

// Linux XP2 RVA 0x208ea60
uint Instance::GetItemCount() const { return m_Items.size(); }

// Linux XP2 RVA 0x2c67ea0
void Instance::ClearItems() {
    m_Items.clear();
    m_bEnacted = false;
    m_bIsDemand = false;
    m_bIsGift = false;
    m_id = 0;
}

// Linux XP2 RVA 0x2c682e0
uint Instance::GetNextItemID() {
    if (!m_Items.size()) return 1;
    uint maximum = 1;
    for (const auto& item : m_Items) {
        if (item->GetID() > maximum) maximum = item->GetID();
    }
    return maximum + 1;
}

// Linux XP2 RVA 0x2c68ef0
Item::Instance* Instance::EditItemByID(uint uiID) {
    for (auto& item : m_Items) {
        if (item->GetID() == uiID) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68f50
const Item::Instance* Instance::GetItemByID(uint uiID) const {
    for (const auto& item : m_Items) {
        if (item->GetID() == uiID) return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68fb0
Item::Instance* Instance::EditItemParent(Item::Instance* pkChildItem) { return pkChildItem && pkChildItem->IsChild() ? EditItemByID(pkChildItem->GetParentID()) : nullptr; }

// Linux XP2 RVA 0x2c68ff0
const Item::Instance* Instance::GetItemParent(const Item::Instance* pkChildItem) const { return pkChildItem && pkChildItem->IsChild() ? GetItemByID(pkChildItem->GetParentID()) : nullptr; }

// Linux XP2 RVA 0x2c696b0
bool Instance::IsExpired() const {
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        if (!(*it)->IsExpired()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c69710
void Instance::SetUnacceptableItem(int index) { if (index >= 0 && index < static_cast<int>(m_Items.size())) m_Items[index]->SetUnacceptable(true); }

// Linux XP2 RVA 0x2c69760
void Instance::SetUnacceptableItemByID(uint uiID) {
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        if ((*it)->GetID() == uiID) {
            (*it)->SetUnacceptable(true);
            break;
        }
    }
}

// Linux XP2 RVA 0x2c697c0
void Instance::SetUnacceptableItems(const Instance::IndexArray& indices) {
    for (int index : indices) {
        if (index >= 0 && index < static_cast<int>(m_Items.size())) m_Items[index]->SetUnacceptable(true);
    }
}

// Linux XP2 RVA 0x2c69840
bool Instance::HasUnacceptableItems() const {
    for (const auto& item : m_Items) {
        if (item && item->IsUnacceptable()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c69de0
void Instance::DoTurn(PlayerTypes ePlayer) {
    if (!m_bEnacted) return;
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        if ((*it)->GetFromPlayer() == ePlayer) (*it)->DoTurn(GetID());
    }
    RemoveExpiredItems();
}

// Linux XP2 RVA 0x2c698a0
void Instance::Enact() {
    if (m_bEnacted) return;
    m_bEnacted = true;
    auto* log = Manager::GetLogFile();
    if (log) {
        log->Message("Turn %d, Enacting Deal id %d for player %d and %d",
                     Game::GetInstance().GetCurrentGameTurn(), GetID(), GetPlayer1(), GetPlayer2());
    }
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        auto* item = it->get();
        if (!item) continue;
        if (log) {
            String::Buffer<512, String::ASCII> description;
            item->MakeLoggingDescription(description.GetBufferWriter(), description.GetBufferSize());
            log->Message(", Enacting Deal Item %s", description.c_str());
        }
        item->Enact(GetID());
    }
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it)
        (*it)->PostEnact(GetID());

    Game::GetInstance().GetSignals().OnDealEnacted.Dispatch(m_ePlayer1, m_ePlayer2, *this);
    RemoveExpiredItems();
    if (m_bIsDemand) {
        Game::GetInstance().GetSignals().OnDemandReceived.Dispatch(
            &Player::Manager::GetInstance().GetPlayer(m_ePlayer1),
            &Player::Manager::GetInstance().GetPlayer(m_ePlayer2));
    }
}

// Linux XP2 RVA 0x2c69b30
void Instance::RemoveExpiredItems() {
    auto* log = Manager::GetLogFile();
    bool signaled = false;
    bool removed = false;
    for (auto it = m_Items.begin(); it != m_Items.end();) {
        if ((*it)->IsExpired()) {
            if (log) {
                if (!removed) {
                    log->Message("Turn %d, Removing expired Deal Items from id %d for player %d and %d",
                                 Game::GetInstance().GetCurrentGameTurn(), GetID(), GetPlayer1(), GetPlayer2());
                }
                String::Buffer<512, String::ASCII> description;
                (*it)->MakeLoggingDescription(description.GetBufferWriter(), description.GetBufferSize());
                log->Message(", Removing expired Deal Item %s", description.c_str());
            }
            if (Game::DiplomaticRelations::Get().IsAtWar((*it)->GetFromPlayer(), (*it)->GetToPlayer()) && !signaled) {
                const bool fromStarted = Game::DiplomaticRelations::Get().StartedWarWith(
                    (*it)->GetFromPlayer(), (*it)->GetToPlayer());
                auto& signal = Game::GetInstance().GetSignals().OnDealItemReneged;
                if (fromStarted)
                    signal.Dispatch((*it)->GetFromPlayer(), (*it)->GetToPlayer(), **it);
                else
                    signal.Dispatch((*it)->GetToPlayer(), (*it)->GetFromPlayer(), **it);
                signaled = true;
            }
            it = RemoveItem(it);
            removed = true;
        } else {
            ++it;
        }
    }
}

} // namespace GameCore::Diplomacy::Deal
