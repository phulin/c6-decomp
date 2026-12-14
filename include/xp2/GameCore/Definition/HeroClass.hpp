#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class HeroClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20e32e0
    const char * GetTypeName() const;
    // XP2 declaration 0x20e32f0
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x21fe780
    void SetArtifactGreatWorkType(const char * artifactGreatWorkType);
    // XP2 declaration 0x21fe800
    void SetCreationProjectType(const char * creationProjectType);
    // XP2 declaration 0x21fe840
    void SetDescription(const char * description);
    // XP2 declaration 0x21fe860
    void SetDiscoveryMinEraType(const char * discoveryMinEraType);
    // XP2 declaration 0x21fe8e0
    void SetEpicGreatWorkType(const char * epicGreatWorkType);
    // XP2 declaration 0x21fe960
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x21fe9a0
    void SetName(const char * name);
    // XP2 declaration 0x21fe9c0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2239920
    HeroClass();
    // XP2 declaration 0x2239a40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d1a0
    // XP2 declaration 0x227d210
    virtual ~HeroClass();
    // XP2 declaration 0x2296a70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296a90
    void SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference);
    // XP2 declaration 0x2296ac0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22dca70
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22dcfa0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x265a6a0
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x265a750
    const char * GetName() const;
    // XP2 declaration 0x265b000
    uint32_t GetArtifactGreatWorkTypeHash() const;
    // XP2 declaration 0x265b140
    uint32_t GetCreationProjectTypeHash() const;
    // XP2 declaration 0x265b1e0
    const char * GetEpicGreatWorkType() const;
    // XP2 declaration 0x265b280
    uint32_t GetEpicGreatWorkTypeHash() const;
    // XP2 declaration 0x265b290
    const char * GetArtifactGreatWorkType() const;
    // XP2 declaration 0x269ed80
    const GameCore::Definition::Era * GetDiscoveryMinEraReference() const;
    // XP2 declaration 0x2c2c140
    uint32_t GetUnitTypeHash() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CreationProjectTypeHash;  // 0x18
    uint32_t m_HeroClassTypeHash;  // 0x1c
    uint32_t m_UnitTypeHash;  // 0x20
    uint32_t m_ArtifactGreatWorkTypeHash;  // 0x24
    uint32_t m_DiscoveryMinEraTypeHash;  // 0x28
    uint32_t m_EpicGreatWorkTypeHash;  // 0x2c
    String::Basic m_CreationProjectType;  // 0x30
    String::Basic m_HeroClassType;  // 0x38
    String::Basic m_UnitType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ArtifactGreatWorkType;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_DiscoveryMinEraType;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EpicGreatWorkType;  // 0x68
    String::Basic m_Description;  // 0x78
    String::Basic m_Name;  // 0x80
    const GameCore::Definition::Era * m_DiscoveryMinEraReference;  // 0x88
    const GameCore::Definition::Unit * m_UnitReference;  // 0x90
};

} // namespace xp2::GameCore::Definition
