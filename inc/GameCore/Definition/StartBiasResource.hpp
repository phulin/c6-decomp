#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class StartBiasResource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_Tier;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_ResourceType;
    const GameCore::Definition::Civilization * m_CivilizationReference;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x226e790
    StartBiasResource() = default;
    // XP2 declaration 0x22804a0
    // XP2 declaration 0x22804d0
    virtual ~StartBiasResource();
    StartBiasResource(const GameCore::Definition::StartBiasResource &);
    StartBiasResource(GameCore::Definition::StartBiasResource &&);
    GameCore::Definition::StartBiasResource & operator=(const GameCore::Definition::StartBiasResource &);
    GameCore::Definition::StartBiasResource & operator=(GameCore::Definition::StartBiasResource &&);
    // XP2 declaration 0x228a5a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226e7f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23057a0
    void SetCollectionIndex(uint32 index);
    const char * GetCivilizationType() const;
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217d40
    void SetCivilizationType(const char * civilizationType);
    const char * GetResourceType() const;
    // XP2 declaration 0x2217d80
    void SetResourceType(const char * resourceType);
    int32 GetTier() const;
    // XP2 declaration 0x226e800
    void SetTier(int32 tier);
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2320ff0
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2321020
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231e480
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
