#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::Plot::ICityAttributes
namespace GameCore::Map::Plot {
class ICityAttributes {
public:
    // XP2 declaration 0x243be60
    ICityAttributes(const GameCore::Map::Plot::ICityAttributes &);
    // XP2 declaration 0x27bbb20
    ICityAttributes(GameCore::Map::Plot::ICityAttributes &&);
    // XP2 declaration 0x27bbc10
    ICityAttributes();
protected:
    // No separate body
    virtual const GameCore::City::Instance * GetCity(GameCore::Player::CityID) const = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::District::Instance * GetDistrict(GameCore::Player::DistrictID) const = 0;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Plot::CityAttributes
namespace GameCore::Map::Plot {
class CityAttributes : public GameCore::Map::Plot::ICityAttributes {
public:
    // XP2 declaration 0x2426880
    CityAttributes(const GameCore::Map::Plot::CityAttributes &);
    // XP2 declaration 0x27bbae0
    CityAttributes(GameCore::Map::Plot::CityAttributes &&);
    // XP2 declaration 0x27bbbf0
    CityAttributes();
    // No separate body
    void ClearPlayer();
    // No separate body
    void ClearWorkingCity();
    // No separate body
    void ClearOwningCity();
    // No separate body
    void SetOwningCity(GameCore::PlayerTypes, GameCore::Player::ComponentID::IDType);
protected:
    GameCore::Map::Plot::Reflection::CityAttributes1 m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold
