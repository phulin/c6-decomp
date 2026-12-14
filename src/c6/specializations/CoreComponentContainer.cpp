// XP2 CoreComponentContainer
// Original specialization sites, retained for comparison with the shared template.

// CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x264c060
// const Component* Game::GetComponentByIndex(Hash index) const {
//     return index < live.size() ? live[index].instance.get() : nullptr;
// }

// CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x264c090
// Component* Game::EditComponentByIndex(Hash index) {
//     return index < live.size() ? live[index].instance.get() : nullptr;
// }

// CoreComponentContainer<GameCore::Game::Component::IInstance>::AddComponent(GameCore::Game::Component::IInstance*, char const*)
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x2662330
// void GameComponents::AddComponent(std::unique_ptr<Component> instance, const char* name) {
//     // The fixed buffer stores at most 255 bytes, but the hash covers the original.
//     const auto text = std::string_view{name ? name : "Unknown"}.substr(0, 255);
//     live.push_back({name ? initialization::MakeHash(name) : 0, std::string(text), {}, std::move(instance)});
// }

// CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentCount() const
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x2667810
// Hash Game::GetComponentCount() const { return static_cast<Hash>(live.size()); }

// CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByName(char const*) const
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x26a8de0
// const Component* GameComponents::GetComponentByName(const char* name) const {
//     if (name)
//         for (const auto& entry : live)
//             if (std::strcmp(entry.name.c_str(), name) == 0) return entry.instance.get();
//     return nullptr;
// }

// CoreComponentContainer<GameCore::Game::Component::IInstance>::CoreComponentContainer()
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x29f5300
// GameComponents::GameComponents() = default;

// CoreComponentContainer<GameCore::Game::Component::IInstance>::~CoreComponentContainer()
// src/c6/components/game_components.cpp
// // Linux XP2 RVA 0x29f5310
// GameComponents::~GameComponents() {
//     while (!live.empty()) live.pop_back();
// }

// CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentCount() const
// src/c6/components/world_turn.cpp
// // Linux XP2 RVA 0x27c4170
// Hash Map::GetComponentCount() const { return live_count; }

// CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)
// src/c6/components/world_turn.cpp
// // Linux XP2 RVA 0x27c4190
// Component* Map::EditComponentByIndex(Hash index) {
//     return index < GetComponentCount() ? entries[index].instance.get() : nullptr;
// }

// CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const
// src/c6/components/world_turn.cpp
// // Linux XP2 RVA 0x2815000
// const Component* Map::GetComponentByIndex(Hash index) const {
//     return index < GetComponentCount() ? entries[index].instance.get() : nullptr;
// }
