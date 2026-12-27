#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Difficulty final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DifficultyTypeHash;
    ::String::Basic m_DifficultyType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x222b7e0
    Difficulty() = default;
    // XP2 declaration 0x227a5e0
    // XP2 declaration 0x227a610
    virtual ~Difficulty();
    Difficulty(const GameCore::Definition::Difficulty &);
    Difficulty(GameCore::Definition::Difficulty &&);
    GameCore::Definition::Difficulty & operator=(const GameCore::Definition::Difficulty &);
    GameCore::Definition::Difficulty & operator=(GameCore::Definition::Difficulty &&);
    // XP2 declaration 0x2282f50
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222b840
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9eb0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bd380
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e9360
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b7b0
    const char * GetTypeName() const;
    // XP2 declaration 0x26db250
    const char * GetDifficultyType() const;
    uint32 GetDifficultyTypeHash() const;
    // XP2 declaration 0x21f2280
    void SetDifficultyType(const char * difficultyType);
    // XP2 declaration 0x295c0a0
    const char * GetName() const;
    // XP2 declaration 0x21f22c0
    void SetName(const char * name);
    // XP2 declaration 0x231b780
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
