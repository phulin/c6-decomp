#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class MomentIllustration : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203180
    void SetGameDataType(const char * gameDataType);
    // XP2 declaration 0x22031a0
    void SetMomentDataType(const char * momentDataType);
    // XP2 declaration 0x22031c0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x22031e0
    void SetTexture(const char * texture);
    // XP2 declaration 0x223f390
    MomentIllustration();
    // XP2 declaration 0x223f420
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e080
    // XP2 declaration 0x227e0c0
    virtual ~MomentIllustration();
    // XP2 declaration 0x22e74d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d000
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_GameDataType;  // 0x18
    std::string m_MomentDataType;  // 0x20
    std::string m_MomentIllustrationType;  // 0x28
    std::string m_Texture;  // 0x30
};

} // namespace GameCore::Definition
