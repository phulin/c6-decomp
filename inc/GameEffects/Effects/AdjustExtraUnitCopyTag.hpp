#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FixedPoint.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/PlayerReference.hpp"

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
