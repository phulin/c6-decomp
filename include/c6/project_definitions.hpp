#pragma once

#include "c6/production.hpp"

namespace c6 {

// The collection borrows immutable project rows in collection order.
// Direct index queries can use the span without building the hash index.
class ProjectDefinitions {
public:
    using Rows = std::span<const ProjectDefinition>;
    explicit ProjectDefinitions(Rows);
    [[nodiscard]] static const ProjectDefinition* At(Rows, std::uint32_t index);
    [[nodiscard]] const ProjectDefinition* Find(std::uint32_t key) const;
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const;
    [[nodiscard]] std::int32_t FindIndex(const char* type) const;
private:
    Rows rows;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> by_hash;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>
public:
    // XP2 declaration 0x22470e0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> &&);
    // XP2 declaration 0x2248650
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a35b0
    void clear();
    // XP2 declaration 0x22f1120
    void reserve(uint32_t count);
    // XP2 declaration 0x22f1160
    void push_back(GameCore::Definition::Project * value);
    // XP2 declaration 0x229abf0
    c6::ProjectDefinitions::iterator begin();
    // XP2 declaration 0x1fe2750
    c6::ProjectDefinitions::const_iterator begin() const;
    // No separate body
    c6::ProjectDefinitions::const_iterator cbegin() const;
    // XP2 declaration 0x229ac00
    c6::ProjectDefinitions::iterator end();
    // XP2 declaration 0x1fe2760
    c6::ProjectDefinitions::const_iterator end() const;
    // No separate body
    c6::ProjectDefinitions::const_iterator cend() const;
    // XP2 declaration 0x210e360
    const GameCore::Definition::Project * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Project * Find(const char *) const;
    // XP2 declaration 0x1ff8f30  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x1fe3e30  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

} // namespace c6
