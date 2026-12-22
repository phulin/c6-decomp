#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.inl"
#include "GameCore/Player/Manager.hpp"
#include "Serialization/HeapMemoryOStream.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantValueType.hpp"
#include "Serialization/MemoryIStream.hpp"
#include "Serialization/HeapMemoryOStream.hpp"
#include "String/Buffer.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "String/BasicT.inl"
#include <algorithm>

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Diplomacy::Deal::Instance&);
IStream& operator>>(IStream&, GameCore::Diplomacy::Deal::Instance&);
}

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

// Linux XP2 RVA 0x2c68040
bool Instance::IsEquivalent(const Instance& rhs) const {
    if (&rhs == this) return true;
    if (m_Items.size() != rhs.m_Items.size()) return false;

    ConstItemPtrArray matched;
    for (const auto& item : m_Items) {
        const Item::Instance* match = rhs.FindEquivalent(*item, &matched);
        if (!match) return false;
        matched.push_back(match);
    }
    return true;
}

// Linux XP2 RVA 0x2c68120
const Item::Instance* Instance::FindEquivalent(const Item::Instance& item, ConstItemPtrArray* skip) const {
    for (const auto& candidate : m_Items) {
        if (skip) {
            bool bSkip = false;
            for (const Item::Instance* pkSkipItem : *skip) {
                if (pkSkipItem == candidate.get()) {
                    bSkip = true;
                    break;
                }
            }
            if (bSkip) continue;
        }
        if (candidate->IsEquivalent(item)) return candidate.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c681e0
bool Instance::RemoveMutuallyExclusiveItems(const Item::Instance& item) {
    bool removed = false;
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        if (it->get() != &item && (*it)->IsMutuallyExclusiveWith(item)) {
            it = RemoveItem(it);
            removed = true;
        } else {
            ++it;
        }
    }
    return removed;
}

// Linux XP2 RVA 0x2c68270
ItemArray::iterator Instance::RemoveItem(ItemArray::iterator item) {
    Item::Instance* removed = item->release();
    auto next = m_Items.erase(item);
    removed->SetDeal(nullptr);
    removed->OnRemoveFromDeal(this);
    delete removed;
    return next;
}

// Linux XP2 RVA 0x2c68350
Item::Instance* Instance::AddItem(Item::Types type) {
    ItemRef item = Manager::CreateDealItem(type);
    Item::Instance* result = item.get();
    AddItem(item);
    return result;
}

// Linux XP2 RVA 0x2c683d0
Item::Instance* Instance::AddItem(Item::Instance* item) {
    if (!item) return nullptr;

    const Item::Instance* old = FindEquivalent(*item, nullptr);
    if (old && !old->IsBidirectional()) RemoveItemByID(old->GetID());

    m_Items.push_back(ItemRef(item));
    item->SetDeal(this);
    (void)GetItemCount();
    if (!m_Items.back()->GetID()) m_Items.back()->SetID(GetNextItemID());
    return m_Items.back().get();
}

// Linux XP2 RVA 0x2c684d0
bool Instance::RemoveItemByID(uint id) {
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        if ((*it)->GetID() == id) {
            ItemPtrArray associated;
            FindAssociatedItems(**it, associated);
            RemoveItem(it);
            for (Item::Instance* linked : associated) RemoveItem(linked);
            return true;
        }
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2c685c0
void Instance::AddItems(ItemArray& items) {
    for (auto& item : items) AddItem(item.release());
    items.clear();
}

// Linux XP2 RVA 0x2c68620
bool Instance::RemoveItem(Item::Instance* item) {
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        if (it->get() == item) {
            ItemPtrArray associated;
            FindAssociatedItems(*item, associated);
            RemoveItem(it);
            for (Item::Instance* linked : associated) RemoveItem(linked);
            return true;
        }
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2c68700
bool Instance::FindAssociatedItems(const Item::Instance& item, ItemPtrArray& associated) {
    associated.clear();
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        Item::Instance* candidate = it->get();
        if (candidate && candidate != &item && item.IsAssociatedWith(*candidate))
            associated.push_back(candidate);
    }
    return associated.size() != 0;
}

// Linux XP2 RVA 0x2c687a0
bool Instance::RemoveItemIndex(uint index) {
    if (m_Items.size() <= index) return false;
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) {
        if (!index) {
            ItemPtrArray associated;
            FindAssociatedItems(**it, associated);
            RemoveItem(it);
            for (Item::Instance* linked : associated) RemoveItem(linked);
            return true;
        }
        --index;
    }
    return false;
}

// Linux XP2 RVA 0x2c68880
uint Instance::GetItemCount(PlayerTypes from, PlayerTypes to, Item::Types type, uint value) const {
    uint count = 0;
    for (const auto& item : GetItems()) {
        if (type != Item::Types::ALL && item->GetType() != static_cast<uint>(type)) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (value != 0xffffffffu && static_cast<uint>(item->GetValueType()) != value) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2c68970
const Item::Instance* Instance::FindItemByValue(PlayerTypes from, PlayerTypes to, Item::Types type,
                                                 uint subtype, uint value) const {
    for (const auto& item : GetItems()) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        if (static_cast<uint>(item->GetValueType()) != value) continue;
        return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68a70
const Item::Instance* Instance::FindItemByType(PlayerTypes from, PlayerTypes to, Item::Types type,
                                                uint subtype) const {
    for (const auto& item : GetItems()) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68b30
const Item::Instance* Instance::FindEnactedItemByValue(PlayerTypes from, PlayerTypes to, Item::Types type,
                                                        uint subtype, uint value) const {
    for (const auto& item : GetItems()) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (!item->IsEnacted() || item->IsExpired()) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        if (static_cast<uint>(item->GetValueType()) != value) continue;
        return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68c40
const Item::Instance* Instance::FindEnactedItemByType(PlayerTypes from, PlayerTypes to, Item::Types type,
                                                       uint subtype) const {
    for (const auto& item : GetItems()) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (!item->IsEnacted() || item->IsExpired()) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68d30
Item::Instance* Instance::EditItemByValue(PlayerTypes from, PlayerTypes to, Item::Types type,
                                          uint subtype, uint value) {
    for (auto& item : m_Items) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        if (static_cast<uint>(item->GetValueType()) != value) continue;
        return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c68e30
Item::Instance* Instance::EditItemByType(PlayerTypes from, PlayerTypes to, Item::Types type, uint subtype) {
    for (auto& item : m_Items) {
        if (item->GetType() != static_cast<uint>(type)) continue;
        if (item->GetFromPlayer() != from || item->GetToPlayer() != to) {
            if (!item->IsBidirectional() || item->GetOtherPlayer(from) != to) continue;
        }
        if (subtype && item->GetSubType() != subtype) continue;
        return item.get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c69030
void Instance::ClearItemsByValue(PlayerTypes from, PlayerTypes to, Item::Types type,
                                 uint subtype, uint value) {
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        Item::Instance* item = it->get();
        if ((type == Item::Types::ALL || item->GetType() == static_cast<uint>(type)) &&
            ((item->GetFromPlayer() == from && item->GetToPlayer() == to) ||
             (item->IsBidirectional() && item->GetOtherPlayer(from) == to)) &&
            (!subtype || item->GetSubType() == subtype) &&
            static_cast<uint>(item->GetValueType()) == value) {
            it = RemoveItem(it);
        } else {
            ++it;
        }
    }
}

// Linux XP2 RVA 0x2c69140
void Instance::ClearItemsByType(PlayerTypes from, PlayerTypes to, Item::Types type, uint subtype) {
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        Item::Instance* item = it->get();
        if ((type == Item::Types::ALL || item->GetType() == static_cast<uint>(type)) &&
            ((item->GetFromPlayer() == from && item->GetToPlayer() == to) ||
             (item->IsBidirectional() && item->GetOtherPlayer(from) == to)) &&
            (!subtype || item->GetSubType() == subtype)) {
            it = RemoveItem(it);
        } else {
            ++it;
        }
    }
}

// Linux XP2 RVA 0x2c69230
ValidationResult Instance::IsValid(ResultsType* results) const {
    if (!Player::Manager::GetInstance().IsAlive(m_ePlayer1) ||
        !Player::Manager::GetInstance().IsAlive(m_ePlayer2) || m_ePlayer2 == m_ePlayer1) {
        if (results) {
            Localization::String message = Localization::Lookup("LOC_DEAL_INVALID_PLAYER");
            Reporting::AddString(*results, 0x87150719u, message);
        }
        return ValidationResult::INVALID;
    }

    ValidationResult result = ValidationResult::VALID;
    for (const auto& item : m_Items) {
        const ValidationResult itemResult = item->IsValid(this, results);
        if (itemResult != ValidationResult::VALID) result = itemResult;
    }
    return result;
}

// Linux XP2 RVA 0x2c69320
ValidationResult Instance::Validate() {
    auto it = m_Items.begin();
    while (it != m_Items.end()) {
        ItemPtrArray associated;
        FindAssociatedItems(**it, associated);
        if (associated.size()) {
            (*it)->ValidateAssociated(associated);
            if (RemoveInvalidItems(nullptr)) it = m_Items.begin();
            else ++it;
        } else {
            ItemArray generated;
            (*it)->MakeAssociated(generated);
            if (generated.size()) {
                ItemPtrArray linked;
                linked.reserve(generated.size());
                for (const auto& item : generated) linked.push_back(item.get());
                AddItems(generated);
                RemoveInvalidItems(&linked);
                it = m_Items.begin();
            } else {
                ++it;
            }
        }
    }
    return IsValid(nullptr);
}

// Linux XP2 RVA 0x2c694f0
bool Instance::RemoveInvalidItems(const ItemPtrArray* ignoreItems) {
    ItemIDArray ids;
    GetItemIDs(ids);
    bool removed = false;
    for (uint id : ids) {
        Item::Instance* item = EditItemByID(id);
        if (!item || item->IsValid(nullptr, nullptr) == ValidationResult::VALID) continue;
        if (!ignoreItems ||
            std::find(ignoreItems->begin(), ignoreItems->end(), item) == ignoreItems->end()) {
            removed = true;
            RemoveItem(item);
        }
    }
    return removed;
}

// Linux XP2 RVA 0x2c69620
uint Instance::GetItemIDs(ItemIDArray& ids) const {
    ids.clear();
    ids.reserve(m_Items.size());
    for (auto it = m_Items.begin(); it != m_Items.end(); ++it) ids.push_back((*it)->GetID());
    return ids.size();
}

// Linux XP2 RVA 0x2c69e90
void Instance::ToVariants(ParameterMap& map) const {
    map.SetVariant(0x197b3dfcu, m_id);
    map.SetVariant(0x8edea579u, static_cast<int>(m_ePlayer1));
    map.SetVariant(0x17d7f4c3u, static_cast<int>(m_ePlayer2));
    map.SetVariant(0xe1b900b5u, m_bEnacted);
    map.SetVariant(0x856cee00u, m_bIsDemand);
    map.SetVariant(0xfd1276c8u, m_bIsGift);

    Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024> stream;
    stream << *this;
    map.SetVariant(0x9740dd19u, Data::VariantValueType::dvt_char8,
                   stream.GetBytes(), 1, stream.GetOffset(), 0x01000000u);
}

// Linux XP2 RVA 0x2c69fb0
void Instance::FromVariants(const ParameterMap& map) {
    const Data::TypedVariant* variant = map.FindVariant(0x9740dd19u);
    if (!variant) return;

    const void* bytes = variant->GetAs<void>();
    const uint count = variant->GetElementCount();
    const uint elementSize = variant->GetElementSize();
    Serialization::MemoryIStream stream(bytes, count * elementSize);
    stream >> *this;
}

} // namespace GameCore::Diplomacy::Deal
