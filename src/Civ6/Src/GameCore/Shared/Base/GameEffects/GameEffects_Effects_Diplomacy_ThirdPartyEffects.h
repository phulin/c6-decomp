#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyThirdPartyEffects final : public GameEffects::Effects::DiplomacySimpleEffect {
    enum ThirdPartyEffectType { TPET_NONE = 0, TPET_DeclaredSurpriseWarOnFriend = 1, TPET_DenoucedFriend = 2, TPET_DeclaredFriendshipWithFriend = 3, TPET_AlliedWithFriend = 4, TPET_DeclaredSurpriseWarOnEnemy = 5, TPET_DenouncedEnemy = 6, TPET_DeclaredFriendshipWithEnemy = 7, TPET_AlliedWithEnemy = 8, TPET_MAX = 9, };
    GameEffects::Effects::DiplomacyThirdPartyEffects::ThirdPartyEffectType m_eEfectType;
    int m_iMaxEffectMagnitude;
    int m_iEffectAmountPerIncident;
    int m_iTurnsForIncidentToFadeOut;
public:
    // XP2 declaration 0x2368260
    static const char * GetTypeName();
    // XP2 declaration 0x2368270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2368400
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23693f0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2369400
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2369410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2368240
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x2368280
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2368160
    GameEffects::Effects::DiplomacyThirdPartyEffects::ThirdPartyEffectType ConvertTPETNameToEnum(const char * pTPETName);
    // XP2 declaration 0x23684f0
    int CalculateDeclaredSurpriseWarOnFriend(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x2368710
    int CalculateDenoucedFriend(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x23688d0
    int CalculateDeclaredFriendshipWithFriend(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x2368aa0
    int CalculateAlliedWithFriend(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x2368c70
    int CalculateDeclaredSurpriseWarOnEnemy(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x2368e90
    int CalculateDenouncedEnemy(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x2369050
    int CalculateDeclaredFriendshipWithEnemy(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
    // XP2 declaration 0x2369220
    int CalculateAlliedWithEnemy(GameCore::PlayerTypes owningPlayer, GameCore::PlayerTypes opponentPlayer);
};

} // namespace GameEffects::Effects
