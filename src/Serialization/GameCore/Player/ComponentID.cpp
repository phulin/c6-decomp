#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/NotificationID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/Functions.hpp"
#include "au/Serialization/GameCore/Player/ComponentID.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9ac60
OStream& operator<<(OStream& saveTo, const GameCore::Player::ComponentID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9acc0
IStream& operator>>(IStream& loadFrom, GameCore::Player::ComponentID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

// Linux XP2 RVA 0x2c9ad10
OStream& operator<<(OStream& saveTo, const GameCore::Player::CityID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9ad70
IStream& operator>>(IStream& loadFrom, GameCore::Player::CityID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

// Linux XP2 RVA 0x2c9adc0
OStream& operator<<(OStream& saveTo, const GameCore::Player::UnitID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9ae20
IStream& operator>>(IStream& loadFrom, GameCore::Player::UnitID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

// Linux XP2 RVA 0x2c9ae70
OStream& operator<<(OStream& saveTo, const GameCore::Player::NotificationID& readFrom) {
    saveTo << static_cast<int16>(readFrom.GetOwner());
    saveTo << static_cast<int16>(readFrom.GetType());
    saveTo << readFrom.GetID();
    return saveTo;
}

// Linux XP2 RVA 0x2c9aed0
IStream& operator>>(IStream& loadFrom, GameCore::Player::NotificationID& writeTo) {
    int16 owner;
    int16 type;
    uint id;
    loadFrom >> owner;
    loadFrom >> type;
    loadFrom >> id;
    static_cast<GameCore::Player::ComponentID&>(writeTo).Set(
        static_cast<GameCore::PlayerTypes>(owner), id,
        static_cast<GameCore::Player::ComponentID::Type>(type));
    return loadFrom;
}

} // namespace Serialization
