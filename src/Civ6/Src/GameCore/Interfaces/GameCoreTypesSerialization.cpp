#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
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

// Overload resolution instantiates the promise pair parameter types.
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/Serialization/FixedPoint.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c9afe0
OStream& operator<<(OStream& out, const GameCore::FixedPoint& value) {
    out << value.GetRaw();
    return out;
}

// Linux XP2 RVA 0x2c9b010
IStream& operator>>(IStream& in, GameCore::FixedPoint& value) {
    int raw;
    in >> raw;
    value.SetRaw(raw);
    return in;
}

} // namespace Serialization
