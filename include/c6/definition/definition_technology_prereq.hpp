#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class TechnologyPrereq : public IProperties {
public:
    std::string m_PrereqTech{};
    std::string m_Technology{};

    // Linux XP2 RVA 0x22198e0
    void SetPrereqTech(const char* value) {
        m_PrereqTech = value ? value : "";
    }
    // Linux XP2 RVA 0x2219900
    void SetTechnology(const char* value) {
        m_Technology = value ? value : "";
    }
    // Linux XP2 RVA 0x2271aa0
    TechnologyPrereq() = default;

    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x252ad50
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2271b00
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereq
    // XP2 declaration 0x2280be0
    // XP2 declaration 0x2280c10
    virtual ~TechnologyPrereq();  // virtual slot 0
    // No separate body
    TechnologyPrereq(const GameCore::Definition::TechnologyPrereq &);
    // No separate body
    TechnologyPrereq(GameCore::Definition::TechnologyPrereq &&);
    // No separate body
    GameCore::Definition::TechnologyPrereq & operator=(const GameCore::Definition::TechnologyPrereq &);
    // No separate body
    GameCore::Definition::TechnologyPrereq & operator=(GameCore::Definition::TechnologyPrereq &&);
    // XP2 declaration 0x2322440
    int32 GetDatabaseRowId() const;
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230ae90
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetPrereqTech() const;
    // No separate body
    const char * GetTechnology() const;
    // XP2 declaration 0x23227a0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // No separate body
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x23227d0
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e920
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    uint32 m_CollectionIndex;  // offset 0x14
    const GameCore::Definition::Technology * m_TechnologyReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class TechnologyPrereqPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2322780
    static const char * GetPropertySql();
    // XP2 declaration 0x2322790
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder
namespace GameCore::Definition {
class TechnologyPrereqTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23227b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23227c0
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyPrereqCollectionBuilder
namespace GameCore::Definition {
class TechnologyPrereqCollectionBuilder {
public:
    // XP2 declaration 0x22199c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22199d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
