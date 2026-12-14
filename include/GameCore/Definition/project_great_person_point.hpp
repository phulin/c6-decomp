#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_GreatPersonPoint : public IProperties {
public:
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x21d60b0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::uint32_t m_PointProgressionModelHash{};
    std::int32_t m_PointProgressionParam1{};
    std::int32_t m_Points{};

    // Linux XP2 RVA 0x2b148a0
    [[nodiscard]] std::uint32_t GetPointProgressionModelHash() const { return m_PointProgressionModelHash; }
    // Linux XP2 RVA 0x21d60d0
    [[nodiscard]] std::int32_t GetPointProgressionParam1() const { return m_PointProgressionParam1; }
    // Linux XP2 RVA 0x21d60c0
    [[nodiscard]] std::int32_t GetPoints() const { return m_Points; }

public:
    // XP2 declaration 0x22069a0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x22069c0
    void SetPointProgressionModel(const char * pointProgressionModel);
    // XP2 declaration 0x2206a00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2243250
    static void Construct();
    // XP2 declaration 0x22432d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22432e0
    void SetPointProgressionParam1(int32_t pointProgressionParam1);
    // XP2 declaration 0x22432f0
    void SetPoints(int32_t points);
    // XP2 declaration 0x227ecf0
    // XP2 declaration 0x227ed30
    void Destruct();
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
};
}
