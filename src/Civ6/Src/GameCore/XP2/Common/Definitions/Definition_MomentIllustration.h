#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class MomentIllustration final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GameDataType;
    ::String::Basic m_MomentDataType;
    ::String::Basic m_MomentIllustrationType;
    ::String::Basic m_Texture;
public:
    // XP2 declaration 0x223f390
    MomentIllustration() = default;
    // XP2 declaration 0x227e080
    // XP2 declaration 0x227e0c0
    MomentIllustration(const GameCore::Definition::MomentIllustration &);
    MomentIllustration(GameCore::Definition::MomentIllustration &&);
    GameCore::Definition::MomentIllustration & operator=(const GameCore::Definition::MomentIllustration &);
    GameCore::Definition::MomentIllustration & operator=(GameCore::Definition::MomentIllustration &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f420
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e74d0
    void SetCollectionIndex(uint32 index);
    const char * GetGameDataType() const;
    // XP2 declaration 0x2203180
    void SetGameDataType(const char * gameDataType);
    const char * GetMomentDataType() const;
    // XP2 declaration 0x22031a0
    void SetMomentDataType(const char * momentDataType);
    const char * GetMomentIllustrationType() const;
    // XP2 declaration 0x22031c0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    const char * GetTexture() const;
    // XP2 declaration 0x22031e0
    void SetTexture(const char * texture);
    // XP2 declaration 0x231d000
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MomentIllustration; }

namespace GameCore::Definition {

class MomentIllustrationCollectionBuilder {
public:
    // XP2 declaration 0x2203200
    static GameCore::Definition::MomentIllustration * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22032e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22032f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::MomentIllustration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MomentIllustration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void MomentIllustration::SetGameDataType(const char * gameDataType) {
    if (gameDataType) {
        m_GameDataType = gameDataType;
    } else {
        m_GameDataType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
    } else {
        m_MomentDataType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) {
        m_MomentIllustrationType = momentIllustrationType;
    } else {
        m_MomentIllustrationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::SetTexture(const char * texture) {
    if (texture) {
        m_Texture = texture;
    } else {
        m_Texture.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * MomentIllustrationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrations";
}
}
namespace GameCore::Definition {
inline const char * MomentIllustrationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameDataType, MomentDataType, MomentIllustrationType, Texture FROM MomentIllustrations"
           " ORDER BY rowid";
}
}
