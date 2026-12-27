#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Project_GreatPersonPoint final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PointProgressionModelHash;
    int32 m_PointProgressionParam1;
    int32 m_Points;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_PointProgressionModel;
    ::String::Basic m_ProjectType;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
    const GameCore::Definition::Project * m_ProjectReference;
public:
    // XP2 declaration 0x2243250
    Project_GreatPersonPoint() = default;
    // XP2 declaration 0x227ecf0
    // XP2 declaration 0x227ed30
    virtual ~Project_GreatPersonPoint();
    Project_GreatPersonPoint(const GameCore::Definition::Project_GreatPersonPoint &);
    Project_GreatPersonPoint(GameCore::Definition::Project_GreatPersonPoint &&);
    GameCore::Definition::Project_GreatPersonPoint & operator=(const GameCore::Definition::Project_GreatPersonPoint &);
    GameCore::Definition::Project_GreatPersonPoint & operator=(GameCore::Definition::Project_GreatPersonPoint &&);
    // XP2 declaration 0x229b020
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22432d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1c40
    void SetCollectionIndex(uint32 index);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x22069a0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    const char * GetPointProgressionModel() const;
    // XP2 declaration 0x2b148a0
    uint32 GetPointProgressionModelHash() const;
    // XP2 declaration 0x22069c0
    void SetPointProgressionModel(const char * pointProgressionModel);
    // XP2 declaration 0x21d60d0
    int32 GetPointProgressionParam1() const;
    // XP2 declaration 0x22432e0
    void SetPointProgressionParam1(int32 pointProgressionParam1);
    // XP2 declaration 0x21d60c0
    int32 GetPoints() const;
    // XP2 declaration 0x22432f0
    void SetPoints(int32 points);
    const char * GetProjectType() const;
    // XP2 declaration 0x2206a00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x21d60b0
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x229b920
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b950
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d5a0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
