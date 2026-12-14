// XP2 RecycledIDContainer
// Original specialization sites, retained for comparison with the shared template.

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x1fcda40
// Hash Player::Size() const { return Hash(cities.size()); }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetLastIndex() const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x20bcfd0
// Id Player::GetLastIndex() const { return Id(peak_slot); }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x20bcfe0
// const Record* Player::GetAtIndex(Id index) const {
//     return Hash(index) < Capacity() ? teleport_operations::FindSlot(cities, Hash(index)) : nullptr;
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Clear()
// src/c6/city_transfer/city_transfer.cpp
// // Linux XP2 RVA 0x2a5c400
// void CityRules::Clear(found_city::Player& manager) {
//     while (!manager.cities.empty()) {
//         auto it = manager.cities.begin();
//         found_city::ReleaseCity(it->second);
//         manager.cities.erase(it);
//         manager.RefreshQueues();
//     }
//     manager.free_slots.clear();
//     for (Hash i = manager.slot_capacity; i != 0; --i)
//         manager.free_slots.push_back(static_cast<std::uint16_t>(i - 1));
//     manager.peak_slot = manager.serial = 0;
//     manager.RefreshQueues();
//     if (manager.owner) manager.owner->city_order.clear();
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Add(GameCore::City::Instance**)
// src/c6/found_city/found_city.cpp
// // Linux XP2 RVA 0x2a5c640
// Record* Player::Add(Id owner, const religion::PlayerReligion& faith, const CityConstruction& context) {
//     while (free_slots.empty() && slot_capacity <= 0xffff) AddBlock();
//     if (free_slots.empty()) return nullptr;
//     const auto slot = free_slots.back();
//     const auto id = ((serial + 1) << 16) | slot;
//     auto& city = cities.try_emplace(id, WorkerCityID{owner, id}, faith, context).first->second;
//     free_slots.pop_back();
//     peak_slot = std::max(peak_slot, Hash(slot));
//     ++serial;
//     RefreshQueues();
//     return &city;
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::AddAt(unsigned int)
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5c950
// Record* Player::AddAt(Hash id, const religion::PlayerReligion& faith, const CityConstruction& context) {
//     const Hash slot = id & 0xffff;
//     Reserve(slot + 1);
//     auto it = cities.lower_bound(slot);
//     if (it != cities.end() && (it->first & 0xffff) == slot) return &it->second;
//     auto entry = std::find(free_slots.rbegin(), free_slots.rend(), slot);
//     if (entry == free_slots.rend()) throw std::invalid_argument("missing free city slot");
//     auto& city = cities.try_emplace(it, id, WorkerCityID{faith.id, id}, faith, context)->second;
//     free_slots.erase(std::prev(entry.base()));
//     peak_slot = std::max(peak_slot, slot);
//     RefreshQueues();
//     return &city;
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Remove(unsigned int)
// src/c6/found_city/found_city.cpp
// // Linux XP2 RVA 0x2a5cb90
// void Player::Remove(Hash id) {
//     const auto slot = static_cast<std::uint16_t>(id);
//     const auto* city = teleport_operations::FindSlot(cities, slot);
//     if (!city) return;
//     while (slot >= slot_capacity) AddBlock();
//     const Hash key = city->key.id;
//     ReleaseCity(cities.at(key));
//     cities.erase(key);
//     free_slots.push_back(slot);
//     RefreshQueues();
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Find(unsigned int) const
// src/c6/teleport_operations/teleport_operations.cpp
// // Linux XP2 RVA 0x2a5cc90
// const found_city::Record* FindSlot(const found_city::Player::List& cities, Hash id) {
//     if (id == UINT32_MAX) return nullptr;
//     // This lookup uses only the slot, even for a stale serial number.
//     const auto slot = id & 0xffff;
//     const auto it = cities.lower_bound(slot);
//     return it != cities.end() && (it->first & 0xffff) == slot ? &it->second : nullptr;
// }

// src/c6/plot_yield/plot_yield.cpp
// // Linux XP2 RVA 0x2a5cc90
// const CityState* Rules::FindCity(Index player, Hash id) const {
//     if (id == 0xffffffffu) return nullptr;
//     // The owner's occupied slots are represented by cities. The native
//     // container indexes the slot without comparing generation bits.
//     for (const auto& city : cities) {
//         if (city.key.owner == player && (city.key.id & 0xffffu) == (id & 0xffffu)) return &city;
//     }
//     return nullptr;
// }

// src/c6/harvest/harvest.cpp
// // Linux XP2 RVA 0x2a5cc90
// Record* World::Find(Id player, Hash city) const {
//     const auto it = build.game.players.find(player);
//     if (city == initialization::none || it == build.game.players.end()) return nullptr;
//     for (auto& [id, record] : it->second.cities)
//         if (std::uint16_t(id) == std::uint16_t(city)) return &record;
//     return nullptr;
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Capacity() const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d340
// Hash Player::Capacity() const { return slot_capacity; }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::BeginIndex(int*) const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d350
// const Record* Player::BeginIndex(Id& cursor) const {
//     cursor = 0;
//     return NextIndex(cursor);
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::NextIndex(int*) const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d360
// const Record* Player::NextIndex(Id& cursor) const {
//     while (cursor <= GetLastIndex()) {
//         if (const auto* city = GetAtIndex(cursor++)) return city;
//     }
//     return nullptr;
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::FreeSize() const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d3c0
// Hash Player::FreeSize() const { return Capacity() - Size(); }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::BeginFreeEntryIndex() const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d3e0
// Hash Player::BeginFreeEntryIndex() const {
//     return free_slots.empty() ? initialization::none : Hash(free_slots.back());
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::NextFreeEntryIndex(unsigned int) const
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d3f0
// Hash Player::NextFreeEntryIndex(Hash index) const {
//     if (index == initialization::none) return index;
//     const auto current = std::ranges::find(free_slots, index);
//     if (current == free_slots.end()) throw std::invalid_argument("not a free city slot");
//     return current == free_slots.begin() ? initialization::none : Hash(*std::prev(current));
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Destroy()
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d420
// void Player::Destroy() {
//     city_transfer::CityRules::Clear(*this);
//     free_slots.clear();
//     slot_capacity = 0;
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Reserve(unsigned int)
// src/c6/found_city/player_cities_stream.cpp
// // Linux XP2 RVA 0x2a5d480
// void Player::Reserve(Hash count) {
//     if (count > 0x10000) throw std::length_error("city slot capacity exceeds 16 bits");
//     while (Capacity() < count) AddBlock();
// }

// RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::AddBlock()
// src/c6/found_city/found_city.cpp
// // Linux XP2 RVA 0x2a5d560
// void Player::AddBlock() {
//     if (slot_capacity > 0xffff) return;
//     const auto first = slot_capacity;
//     slot_capacity += 8;
//     // Records supplied by a loading fixture may already occupy some slots.
//     for (Hash i = first; i < slot_capacity; ++i) {
//         if (!teleport_operations::FindSlot(cities, i))
//             free_slots.push_front(static_cast<std::uint16_t>(i));
//     }
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Clear()
// src/c6/district_placement.cpp
// // Linux XP2 RVA 0x2ae3b30
// void PlayerDistrictProduction::Clear() {
//     districts.clear();
//     free_slots.clear();
//     for (std::uint32_t i = 0; i < slot_capacity; ++i)
//         free_slots.push_back(static_cast<std::uint16_t>(i));
//     peak_slot = district_serial = 0;
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Add(GameCore::District::Instance**)
// src/c6/district_placement.cpp
// // Linux XP2 RVA 0x2ae3db0
// bool PlayerDistrictProduction::Add(DistrictWork& work) {
//     // A loader may have supplied occupied rows directly before the first allocation.
//     do {
//         if (free_slots.empty()) AddBlock();
//         if (free_slots.empty()) return false;
//         if (occupied_slot(districts, free_slots.front()) == districts.end()) break;
//         free_slots.pop_front();
//     } while (true);
//     const auto slot = free_slots.front();
//     free_slots.pop_front();
//     peak_slot = std::max(peak_slot, std::uint32_t{slot});
//     district_serial += 0x10000u;
//     work.id = district_serial | slot;
//     districts.emplace(work.id, &work);
//     return true;
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::AddAt(unsigned int)
// src/c6/district_placement.cpp
// // Linux XP2 RVA 0x2ae3f60
// const DistrictWork* PlayerDistrictProduction::AddAt(std::uint32_t id, DistrictWork& work) {
//     const auto slot = static_cast<std::uint16_t>(id);
//     Reserve(std::uint32_t{slot} + 1);
//     const auto current = occupied_slot(districts, slot);
//     if (current != districts.end()) return current->second;
//     const auto it = std::ranges::find(free_slots, slot);
//     if (it == free_slots.end()) throw std::logic_error("unlinked district slot");
//     free_slots.erase(it);
//     peak_slot = std::max(peak_slot, std::uint32_t{slot});
//     work.id = id;
//     districts.emplace(id, &work);
//     return &work;
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Remove(unsigned int)
// src/c6/district_placement.cpp
// // Linux XP2 RVA 0x2ae4190
// bool PlayerDistrictProduction::Remove(std::uint32_t id) {
//     const auto slot = static_cast<std::uint16_t>(id);
//     const auto it = occupied_slot(districts, slot);
//     if (it == districts.end()) return false;
//     districts.erase(it);
//     if (slot < slot_capacity) {
//         std::erase(free_slots, slot); // Directly loaded records can predate the free list.
//         free_slots.push_front(slot);
//     }
//     return true;
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Find(unsigned int) const
// src/c6/deploy_operations/deploy_operations.cpp
// // Linux XP2 RVA 0x2ae4290
// const CaptureDistrict* FindSlot(std::span<const CaptureDistrict> districts, Hash id) {
//     if (id == UINT32_MAX) return nullptr;
//     for (const auto& district : districts) {
//         if ((district.key.id & 0xffff) == (id & 0xffff)) return &district;
//     }
//     return nullptr;
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Destroy()
// src/c6/initialization/district_stream.cpp
// // Linux XP2 RVA 0x2ae4b70
// void DistrictStream::DestroyContainer(PlayerDistrictProduction& roster) {
//     roster.Clear();
//     roster.free_slots.clear();
//     roster.slot_capacity = 0;
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Reserve(unsigned int)
// src/c6/district_placement.cpp
// // Linux XP2 RVA 0x2ae4bd0
// void PlayerDistrictProduction::Reserve(std::uint32_t count) {
//     if (count <= slot_capacity) return;
//     const auto delta = count - slot_capacity;
//     const auto blocks = (delta >> 3) + ((delta & 7) != 0);
//     for (std::uint32_t i = 0; i < blocks && slot_capacity <= 0xffffu; ++i) AddBlock();
// }

// RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::AddBlock()
// src/c6/district_placement.cpp
// // Linux XP2 RVA 0x2ae4cb0
// void PlayerDistrictProduction::AddBlock() {
//     if (slot_capacity > 0xffffu) return;
//     const auto end = slot_capacity + 8;
//     for (; slot_capacity < end; ++slot_capacity)
//         free_slots.push_back(static_cast<std::uint16_t>(slot_capacity));
// }

// RecycledIDContainer<GameCore::Formation::Instance, 8u, 16u>::Clear()
// src/c6/formation_commands/formation_commands.cpp
// // Linux XP2 RVA 0x2b05290
// void Formations::Clear() {
//     const auto capacity = Capacity();
//     while (!empty()) erase(begin());
//     slots = {};
//     slots.Extend(0, capacity);
// }

// RecycledIDContainer<GameCore::Formation::Instance, 8u, 16u>::AddAt(unsigned int)
// src/c6/formation_commands/formation_commands.cpp
// // Linux XP2 RVA 0x2b05500
// Formation* Formations::AddAt(Id key) {
//     // AddAt returns the occupied slot unchanged. A new instance receives its
//     // identity from the subsequent archive load, not from the slot selector.
//     const auto slot = key & 0xffff;
//     Reserve(slot + 1);
//     auto existing = lower_bound(slot);
//     if (existing != end() && (existing->first & 0xffff) == slot) return &existing->second;
//     slots.ReserveSlot(size(), key);
//     return &try_emplace(key).first->second;
// }

// RecycledIDContainer<GameCore::Formation::Instance, 8u, 16u>::Capacity() const
// src/c6/formation_commands/formation_commands.cpp
// // Linux XP2 RVA 0x2b05890
// Id Formations::Capacity() const {
//     const auto extent = size() + slots.released.size();
//     if (extent > 0x10000) throw std::length_error("too many formation slots");
//     return (Id(extent) + 7u) & ~7u;
// }

// RecycledIDContainer<GameCore::Formation::Instance, 8u, 16u>::Destroy()
// src/c6/formation_commands/formation_commands.cpp
// // Linux XP2 RVA 0x2b059f0
// void Formations::Destroy() {
//     Clear();
//     slots.released.clear();
// }

// RecycledIDContainer<GameCore::Formation::Instance, 8u, 16u>::Reserve(unsigned int)
// src/c6/formation_commands/formation_commands.cpp
// // Linux XP2 RVA 0x2b05a50
// void Formations::Reserve(Id count) {
//     if (count > 0x10000) throw std::length_error("formation capacity exceeds 16 bits");
//     if (count > Capacity()) slots.Extend(size(), (count + 7u) & ~7u);
// }

// RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::Clear()
// src/c6/governors/governors.cpp
// // Linux XP2 RVA 0x2b0d3b0
// void Governors::ClearInstances() {
//     instances.clear();
//     free_slots.clear();
//     for (Hash i = 0; i < capacity; ++i) free_slots.push_back(i);
//     generation = 0;
// }

// RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::Add(GameCore::Governor::Instance**)
// src/c6/governors/governors.cpp
// // Linux XP2 RVA 0x2b0d610
// Instance* Governors::Add() {
//     if (free_slots.empty()) AddBlock();
//     if (free_slots.empty()) return nullptr;
//     const Hash slot = free_slots.front();
//     free_slots.pop_front();
//     auto& g = instances.try_emplace(slot, rules).first->second;
//     generation += 0x10000;
//     // Fold the caller's SetID into the pointer-returning allocation helper.
//     g.SetID(generation | slot);
//     return &g;
// }

// RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::Destroy()
// src/c6/governors/governors.cpp
// // Linux XP2 RVA 0x2b0de20
// void Governors::DestroyInstances() {
//     ClearInstances();
//     free_slots.clear();
//     capacity = 0;
// }

// RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::Reserve(unsigned int)
// src/c6/governors/governors.cpp
// // Linux XP2 RVA 0x2b0de80
// void Governors::Reserve(Hash count) {
//     if (count > 0x10000u) throw std::length_error("governor capacity exceeds 16 bits");
//     while (capacity < count) AddBlock();
// }

// RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::AddAt(unsigned int)
// src/c6/governors/governors.cpp
// // Linux XP2 RVA 0x2b0dee0
// Instance* Governors::AddAt(Hash id) {
//     const Hash slot = id & 0xffffu;
//     Reserve(slot + 1);
//     if (auto it = instances.find(slot); it != instances.end()) return &it->second;
//     const auto vacant = std::ranges::find(free_slots, slot);
//     if (vacant == free_slots.end()) throw std::logic_error("missing free governor slot");
//     free_slots.erase(vacant);
//     return &instances.try_emplace(slot, rules).first->second;
// }

// RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::AddBlock()
// src/c6/governors/governors.cpp
// // Linux XP2 RVA 0x2b0e190
// void Governors::AddBlock() {
//     if (capacity > 0xffffu) return;
//     for (Hash i = 0; i < 8; ++i) free_slots.push_back(capacity++);
// }

// RecycledIDContainer<GameCore::Map::Territory::Instance, 8u, 16u>::Find(unsigned int) const
// src/c6/terrain/terrain.cpp
// // Linux XP2 RVA 0x2d1f500
// const Territory* Territories::Find(Id id) const {
//     if (id == -1) return nullptr;
//     const auto it = entries.find(std::uint16_t(id));
//     return it == entries.end() ? nullptr : &it->second;
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::RecycledIDContainer()
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2ba9800
// void GrantPlayer::ConstructUnitSlots() {
//     if (!units.empty() || !movement.units.empty())
//         throw std::logic_error("constructing a unit container with live slots");
//     unit_slots = {};
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::~RecycledIDContainer()
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2baa140
// void GrantPlayer::ReleaseUnitSlots() {
//     DestroyUnitSlots();
//     unit_slots = {};
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Clear()
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2baa170
// void UnitManager::Clear(GrantPlayer& player) {
//     const auto capacity = player.UnitCapacity();
//     while (!player.units.empty()) {
//         auto it = player.units.begin();
//         ReleaseUnit(it->second, player.grants ? player.grants->unit_validation : nullptr);
//         player.movement.units.erase(it->first);
//         player.units.erase(it);
//     }
//     player.movement.units.clear();
//     auto& free = player.unit_slots.released;
//     free.resize(capacity);
//     for (std::size_t i = 0; i < capacity; ++i)
//         free[i] = static_cast<std::uint16_t>(capacity - 1 - i);
//     player.unit_slots.serial = 0;
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Add(GameCore::Unit::Instance**)
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2baa4f0
// StartingUnit* GrantPlayer::AddUnitSlot() {
//     if (units.size() >= 0x10000) return nullptr;
//     const auto id = unit_slots.Allocate(units.size());
//     if (FindUnitSlot(id & 0xffff) || movement.units.contains(id))
//         throw std::logic_error("unit slot already in use");
//     return insert_unit(*this, id);
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Find(unsigned int) const
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2baa650
// StartingUnit* GrantPlayer::FindUnitSlot(Hash id) {
//     if (id == none) return nullptr;
//     const auto slot = id & 0xffff;
//     const auto it = units.lower_bound(slot);
//     return it != units.end() && (it->first & 0xffff) == slot ? &it->second : nullptr;
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::AddAt(unsigned int)
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2baa6b0
// StartingUnit* GrantPlayer::AddUnitSlotAt(Hash id) {
//     if (auto* previous = FindUnitSlot(id & 0xffff)) return previous;
//     unit_slots.ReserveSlot(units.size(), id);
//     return insert_unit(*this, id);
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Remove(unsigned int)
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2baa8e0
// GrantPlayer::List::iterator GrantPlayer::RemoveUnitSlot(Hash id) {
//     const auto slot = id & 0xffff;
//     auto it = units.lower_bound(slot);
//     if (it == units.end() || (it->first & 0xffff) != slot) return units.end();
//     ReleaseUnit(it->second, grants ? grants->unit_validation : nullptr);
//     movement.units.erase(it->first);
//     unit_slots.released.push_back(static_cast<std::uint16_t>(slot));
//     return units.erase(it);
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Capacity() const
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2bab610
// Hash GrantPlayer::UnitCapacity() const {
//     const auto extent = units.size() + unit_slots.released.size();
//     if (extent > 0x10000) throw std::length_error("too many unit slots");
//     return (Hash(extent) + 7u) & ~7u;
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Destroy()
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2babd80
// void GrantPlayer::DestroyUnitSlots() {
//     UnitManager::Clear(*this);
//     unit_slots.released.clear();
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Reserve(unsigned int)
// src/c6/initialization/player_stream.cpp
// // Linux XP2 RVA 0x2babde0
// void PlayerUnitStream::Reserve(Hash count) const {
//     auto& owner = manager.owner;
//     if (count > max_slots) throw std::length_error("unit capacity exceeds 16 bits");
//     if (count > owner.UnitCapacity()) owner.unit_slots.Extend(owner.units.size(), (count + 7u) & ~7u);
// }

// RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::Remove(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator&)
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2ba9780
// GrantPlayer::List::iterator GrantPlayer::RemoveUnitSlot(List::iterator it) {
//     return it == units.end() ? it : RemoveUnitSlot(it->first);
// }
