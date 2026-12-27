#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~MomentIllustration();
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
