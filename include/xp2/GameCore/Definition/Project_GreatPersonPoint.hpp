#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Project_GreatPersonPoint : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22069a0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x22069c0
    void SetPointProgressionModel(const char * pointProgressionModel);
    // XP2 declaration 0x2206a00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2243250
    Project_GreatPersonPoint();
    // XP2 declaration 0x22432d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22432e0
    void SetPointProgressionParam1(int32_t pointProgressionParam1);
    // XP2 declaration 0x22432f0
    void SetPoints(int32_t points);
    // XP2 declaration 0x227ecf0
    // XP2 declaration 0x227ed30
    virtual ~Project_GreatPersonPoint();
    // XP2 declaration 0x229b020
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229b920
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x229b950
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x22f1c40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d5a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_PointProgressionModelHash;  // 0x18
    int32_t m_PointProgressionParam1;  // 0x1c
    int32_t m_Points;  // 0x20
    String::Basic m_GreatPersonClassType;  // 0x28
    String::Basic m_PointProgressionModel;  // 0x30
    String::Basic m_ProjectType;  // 0x38
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // 0x40
    const GameCore::Definition::Project * m_ProjectReference;  // 0x48
};

} // namespace xp2::GameCore::Definition
