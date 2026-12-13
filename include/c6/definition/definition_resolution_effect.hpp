#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ResolutionEffect : public IProperties {
public:
    std::string m_ModifierId{};

    // Linux XP2 RVA 0x2907880
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

    std::int32_t m_WhichEffect{};

    // Linux XP2 RVA 0x242c490
    [[nodiscard]] std::int32_t GetWhichEffect() const { return m_WhichEffect; }

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionEffect
    // XP2 declaration 0x226b470
    ResolutionEffect();
    // XP2 declaration 0x227fad0
    // XP2 declaration 0x227fb00
    virtual ~ResolutionEffect();  // virtual slot 0
    // No separate body
    ResolutionEffect(const GameCore::Definition::ResolutionEffect &);
    // No separate body
    ResolutionEffect(GameCore::Definition::ResolutionEffect &&);
    // No separate body
    GameCore::Definition::ResolutionEffect & operator=(const GameCore::Definition::ResolutionEffect &);
    // No separate body
    GameCore::Definition::ResolutionEffect & operator=(GameCore::Definition::ResolutionEffect &&);
    // XP2 declaration 0x231f590
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226b4d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fc990
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2215020
    void SetModifierId(const char * modifierId);
    // No separate body
    int32 GetResolutionEffectId() const;
    // XP2 declaration 0x226b4e0
    void SetResolutionEffectId(int32 resolutionEffectId);
    // No separate body
    const char * GetResolutionType() const;
    // XP2 declaration 0x2215040
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x226b4f0
    void SetWhichEffect(int32 whichEffect);
    // XP2 declaration 0x231dd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_ResolutionEffectId;  // offset 0x18
    String::Basic m_ResolutionType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionEffectCollectionBuilder
namespace GameCore::Definition {
class ResolutionEffectCollectionBuilder {
public:
    // XP2 declaration 0x2215060
    static GameCore::Definition::ResolutionEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215150
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
