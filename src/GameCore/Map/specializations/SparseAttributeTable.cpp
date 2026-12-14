// XP2 GameCore::Map::(anonymous namespace in Route_Instance.cpp:0)::SparseAttributeTable
// Original specialization sites, retained for comparison with the shared template.

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::SparseAttributeTable()
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bcffd0
// PortalTable::PortalTable() = default;

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::Initialize(unsigned int, unsigned int)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0080
// void PortalTable::Initialize(std::uint32_t w, std::uint32_t h) {
//     width = w;
//     height = h;
//     slots.assign(w * h, 0);
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::Reserve(unsigned int)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0340
// void PortalTable::Reserve(std::uint32_t count) { portals.reserve(count); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::AddAt(int)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0350
// AreaPortal* PortalTable::AddAt(Id index, const Map& map, const Layers& layers) {
//     if (std::uint32_t(index) >= slots.size()) return nullptr;
//     auto& slot = slots[index];
//     if (slot) return &portals[slot - 1];
//     portals.emplace_back(map, layers);
//     slot = std::uint16_t(portals.size());
//     return &portals.back();
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetWidth() const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd03d0
// std::uint32_t PortalTable::GetWidth() const { return width; }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetHeight() const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd03e0
// std::uint32_t PortalTable::GetHeight() const { return height; }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetInstanceCount() const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd03f0
// std::uint32_t PortalTable::GetInstanceCount() const { return portals.size(); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::begin() const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0400
// PortalTable::const_iterator PortalTable::begin() const { return portals.begin(); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::end() const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0410
// PortalTable::const_iterator PortalTable::end() const { return portals.end(); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetAt(int) const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0430
// const AreaPortal* PortalTable::GetAt(Id index) const {
//     if (std::uint32_t(index) >= slots.size() || !slots[index]) return nullptr;
//     return &portals[slots[index] - 1];
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetAt(int, int) const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0490
// const AreaPortal* PortalTable::GetAt(Id x, Id y) const { return GetAt(Id(x + width * y)); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::EditAt(GameCore::PlotCoord const&)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0570
// AreaPortal* PortalTable::EditAt(PlotCoord p) { return EditAt(Id(p.x + width * p.y)); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::AddAt(GameCore::PlotCoord const&)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0580
// AreaPortal* PortalTable::AddAt(PlotCoord p, const Map& map, const Layers& layers) {
//     return AddAt(Id(p.x + width * p.y), map, layers);
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::RemoveAt(GameCore::PlotCoord const&)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd07a0
// void PortalTable::RemoveAt(PlotCoord p) { RemoveAt(Id(p.x + width * p.y)); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::begin()
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd08b0
// PortalTable::iterator PortalTable::begin() { return portals.begin(); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::end()
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd08c0
// PortalTable::iterator PortalTable::end() { return portals.end(); }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetAtInstanceIndex(unsigned int) const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd08e0
// const AreaPortal* PortalTable::GetAtInstanceIndex(std::uint32_t i) const {
//     return i < portals.size() ? &portals[i] : nullptr;
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::~SparseAttributeTable()
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0a30
// PortalTable::~PortalTable() = default;

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::EditAt(int)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0b70
// AreaPortal* PortalTable::EditAt(Id index) {
//     if (std::uint32_t(index) >= slots.size() || !slots[index]) return nullptr;
//     return &portals[slots[index] - 1];
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::RemoveAt(int)
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2bd0bc0
// void PortalTable::RemoveAt(Id index) {
//     if (std::uint32_t(index) >= slots.size() || !slots[index]) return;
//     const auto slot = slots[index];
//     slots[index] = 0;
//     if (slot != portals.size()) {
//         portals[slot - 1] = std::move(portals.back());
//         for (auto& entry : slots)
//             if (entry == portals.size()) entry = slot;
//     }
//     portals.pop_back();
// }

// GameCore::Map::(anonymous namespace)::SparseAttributeTable<GameCore::Map::Route::Portal::AreaInstance>::GetInstanceCount() const
// src/c6/routes/routes.cpp
// // Linux XP2 RVA 0x2ccc790
// std::uint32_t PortalTable::GetInstanceCount() const { return portals.size(); }
