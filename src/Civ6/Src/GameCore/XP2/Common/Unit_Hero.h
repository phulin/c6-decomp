#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Unit { class Hero; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Hero &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Hero &);
}

namespace GameCore::Unit {

class Hero {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Hero &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Hero &);
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    GameCore::HeroClassTypes m_eClass;
    GameCore::Player::CityID m_kOriginCityID;
public:
    // XP2 declaration 0x2c1bbe0
    Hero();
    // XP2 declaration 0x2c1bc60
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c1bc30
    void Reset();
    // XP2 declaration 0x265ae40
    bool IsHero() const;
    // XP2 declaration 0x2c1bca0
    void Set(GameCore::HeroClassTypes eHeroClass);
    // XP2 declaration 0x265afc0
    GameCore::HeroClassTypes GetClass() const;
    // XP2 declaration 0x2c1bd10
    GameCore::Definition::HeroClassReference GetClassDefinition() const;
    // XP2 declaration 0x265b2c0
    const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x2c1bd40
    AutoVariableString toString() const;
    // XP2 declaration 0x265af90
    GameCore::Player::CityID GetOriginCityID() const;
    // XP2 declaration 0x2c1bd90
    void SetOriginCityID(const GameCore::Player::CityID & kCityID);
    // XP2 declaration 0x2c1bdc0
    void DoEndTurn();
};

} // namespace GameCore::Unit

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
namespace GameCore::Unit {
inline Player::CityID Hero::GetOriginCityID() const {
    return m_kOriginCityID;
}
}
namespace GameCore::Unit {
inline bool Hero::IsHero() const {
    return m_eClass != HeroClassTypes::NO_HERO_CLASS;
}
}
namespace GameCore::Unit {
inline const Instance* Hero::GetUnit() const {
    return m_pUnit.get();
}
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x265afc0
inline HeroClassTypes Hero::GetClass() const { return m_eClass; }

} // namespace GameCore::Unit
