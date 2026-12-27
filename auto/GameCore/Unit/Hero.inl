#pragma once
#include "GameCore/Unit/Hero.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
namespace GameCore::Unit {
inline Player::CityID Hero::GetOriginCityID() const {
    return m_kOriginCityID;
}
}
namespace GameCore::Unit {
inline void Hero::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}
}
namespace GameCore::Unit {
inline void Hero::Reset() {
    m_eClass = HeroClassTypes::NO_HERO_CLASS;
    m_kOriginCityID = Player::CityID();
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
inline void Hero::SetOriginCityID(const Player::CityID& kCityID) {
    if (kCityID.IsValid()) m_kOriginCityID = kCityID;
}
}
namespace GameCore::Unit {
inline void Hero::Set(HeroClassTypes eHeroClass) {
    if (m_pUnit != nullptr) {
        m_eClass = eHeroClass;
        if (eHeroClass == HeroClassTypes::NO_HERO_CLASS) return;
        const int charges = Game::HeroesManager::GetHeroClassBaseCharges(eHeroClass);
        if (charges > 0) m_pUnit->SetActionCharges(charges);
    }
}
}
namespace GameCore::Unit {
inline Hero::Hero() : m_pUnit(nullptr), m_eClass(HeroClassTypes::NO_HERO_CLASS) {
    Reset();
}
}
