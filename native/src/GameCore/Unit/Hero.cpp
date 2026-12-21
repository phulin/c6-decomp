#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/Hero.hpp"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x265af90
Player::CityID Hero::GetOriginCityID() const {
    return m_kOriginCityID;
}

// Linux XP2 RVA 0x2c1bc60
void Hero::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c1bc30
void Hero::Reset() {
    m_eClass = HeroClassTypes::NO_HERO_CLASS;
    m_kOriginCityID = Player::CityID();
}

// Linux XP2 RVA 0x265ae40
bool Hero::IsHero() const {
    return m_eClass != HeroClassTypes::NO_HERO_CLASS;
}

// Linux XP2 RVA 0x265b2c0
const Instance* Hero::GetUnit() const {
    return m_pUnit.get();
}

// Linux XP2 RVA 0x2c1bd90
void Hero::SetOriginCityID(const Player::CityID& kCityID) {
    if (kCityID.IsValid()) m_kOriginCityID = kCityID;
}

// Linux XP2 RVA 0x2c1bca0
void Hero::Set(HeroClassTypes eHeroClass) {
    if (m_pUnit != nullptr) {
        m_eClass = eHeroClass;
        if (eHeroClass == HeroClassTypes::NO_HERO_CLASS) return;
        const int charges = Game::HeroesManager::GetHeroClassBaseCharges(eHeroClass);
        if (charges > 0) m_pUnit->SetActionCharges(charges);
    }
}

// Linux XP2 RVA 0x2c1bbe0
Hero::Hero() : m_pUnit(nullptr), m_eClass(HeroClassTypes::NO_HERO_CLASS) {
    Reset();
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x265afc0
GameCore::HeroClassTypes GameCore::Unit::Hero::GetClass() const { return m_eClass; }
