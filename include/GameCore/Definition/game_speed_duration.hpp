#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Duration : public IProperties {
public:
    std::int32_t m_NumberOfTurnsOnStandard{};
    std::int32_t m_NumberOfTurnsScaled{};

    // Linux XP2 RVA 0x2be5a00
    [[nodiscard]] std::int32_t GetNumberOfTurnsOnStandard() const { return m_NumberOfTurnsOnStandard; }
    // Linux XP2 RVA 0x2be5a10
    [[nodiscard]] std::int32_t GetNumberOfTurnsScaled() const { return m_NumberOfTurnsScaled; }

public:
    // XP2 declaration 0x21f9d20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // XP2 declaration 0x22353e0
    static void Construct();
    // XP2 declaration 0x2235420
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235430
    void SetNumberOfTurnsOnStandard(int32_t numberOfTurnsOnStandard);
    // XP2 declaration 0x2235440
    void SetNumberOfTurnsScaled(int32_t numberOfTurnsScaled);
    // XP2 declaration 0x227c1d0
    // XP2 declaration 0x227c200
    void Destruct();
    // XP2 declaration 0x2294240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22ce5c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c140
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
