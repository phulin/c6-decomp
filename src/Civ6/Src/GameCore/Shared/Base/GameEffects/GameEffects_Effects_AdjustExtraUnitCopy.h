#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustExtraUnitCopy final : public GameEffects::IModifierEffect {
    GameCore::UnitTypes m_Unit;
    int m_Amount;
public:
    // XP2 declaration 0x2488490
    AdjustExtraUnitCopy() = default;
    AdjustExtraUnitCopy(const GameEffects::Effects::AdjustExtraUnitCopy &);
    AdjustExtraUnitCopy(GameEffects::Effects::AdjustExtraUnitCopy &&);
    GameEffects::Effects::AdjustExtraUnitCopy & operator=(const GameEffects::Effects::AdjustExtraUnitCopy &);
    GameEffects::Effects::AdjustExtraUnitCopy & operator=(GameEffects::Effects::AdjustExtraUnitCopy &&);
    // XP2 declaration 0x2431b50
    // XP2 declaration 0x2431b60
    virtual ~AdjustExtraUnitCopy();
    // XP2 declaration 0x234b890
    static const char * GetTypeName();
    // XP2 declaration 0x234b8a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234b8b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234b970
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x234b980
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x2431b20
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x2431b30
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x234b990
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x234ba40
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x234ba00
    bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234bab0
    bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x234ba20
    bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234bad0
    bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2431b40
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x234baf0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x234bb00
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x234bb10
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

// Linux XP2 RVA 0x2431b50
// Linux XP2 RVA 0x2431b60
inline AdjustExtraUnitCopy::~AdjustExtraUnitCopy() {}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2431b20
inline void GameEffects::Effects::AdjustExtraUnitCopy::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431b30
inline void GameEffects::Effects::AdjustExtraUnitCopy::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431b40
inline bool GameEffects::Effects::AdjustExtraUnitCopy::SupportsRemove() const {
    return true;
}
