#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class CivicPrereq : public IProperties {
public:
    std::string m_Civic{};
    std::string m_PrereqCivic{};

    // Linux XP2 RVA 0x21ef600
    void SetCivic(const char* value) {
        m_Civic = value ? value : "";
    }
    // Linux XP2 RVA 0x21ef620
    void SetPrereqCivic(const char* value) {
        m_PrereqCivic = value ? value : "";
    }
    // Linux XP2 RVA 0x2229510
    CivicPrereq() = default;

    const Civic* m_PrereqCivicReference{};

    // Linux XP2 RVA 0x2520100
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2229570
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereq
    // XP2 declaration 0x2279c30
    // XP2 declaration 0x2279c60
    virtual ~CivicPrereq();  // virtual slot 0
    // No separate body
    CivicPrereq(const GameCore::Definition::CivicPrereq &);
    // No separate body
    CivicPrereq(GameCore::Definition::CivicPrereq &&);
    // No separate body
    GameCore::Definition::CivicPrereq & operator=(const GameCore::Definition::CivicPrereq &);
    // No separate body
    GameCore::Definition::CivicPrereq & operator=(GameCore::Definition::CivicPrereq &&);
    // XP2 declaration 0x2288f60
    int32 GetDatabaseRowId() const;
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b6ee0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivic() const;
    // No separate body
    const char * GetPrereqCivic() const;
    // No separate body
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x2289630
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x2289660
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x231b310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    uint32 m_CollectionIndex;  // offset 0x14
    const GameCore::Definition::Civic * m_CivicReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class CivicPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22895f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289620
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * civicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class CivicPrereqPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2289640
    static const char * GetPropertySql();
    // XP2 declaration 0x2289650
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicPrereqCollectionBuilder
namespace GameCore::Definition {
class CivicPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ef6e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef6f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
