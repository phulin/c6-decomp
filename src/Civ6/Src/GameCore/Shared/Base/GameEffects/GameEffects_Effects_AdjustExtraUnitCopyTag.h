#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustExtraUnitCopyTag final : public GameEffects::IModifierEffect {
    std::string m_Tag;
    int m_Amount;
public:
    // XP2 declaration 0x2488a10
    AdjustExtraUnitCopyTag();
    AdjustExtraUnitCopyTag(const GameEffects::Effects::AdjustExtraUnitCopyTag &);
    AdjustExtraUnitCopyTag(GameEffects::Effects::AdjustExtraUnitCopyTag &&);
    GameEffects::Effects::AdjustExtraUnitCopyTag & operator=(const GameEffects::Effects::AdjustExtraUnitCopyTag &);
    GameEffects::Effects::AdjustExtraUnitCopyTag & operator=(GameEffects::Effects::AdjustExtraUnitCopyTag &&);
    // XP2 declaration 0x2431bb0
    // XP2 declaration 0x2431bd0
    virtual ~AdjustExtraUnitCopyTag() = default;
    // XP2 declaration 0x234bb20
    static const char * GetTypeName();
    // XP2 declaration 0x234bb30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234bb40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234bc80
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x234bc90
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x2431b80
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x2431b90
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x234bca0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x234bdf0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x234bd10
    bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234be60
    bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x234bd80
    bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234bed0
    bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2431ba0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x234bf40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x234bf50
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x234bf60
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2488a10
inline AdjustExtraUnitCopyTag::AdjustExtraUnitCopyTag()
    : m_Tag() {}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2431b80
inline void GameEffects::Effects::AdjustExtraUnitCopyTag::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431b90
inline void GameEffects::Effects::AdjustExtraUnitCopyTag::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431ba0
inline bool GameEffects::Effects::AdjustExtraUnitCopyTag::SupportsRemove() const {
    return true;
}
