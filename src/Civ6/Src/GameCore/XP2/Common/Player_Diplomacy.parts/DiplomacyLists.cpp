#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "au/Serialization/GameCore/Player/DiplomacyLists.cpp.h"

namespace Serialization {
const int CurrentGossipTypeCountListVersion = 1;
const int CurrentOldPromiseTypeMadeListVersion = 1;
const int CurrentPromiseTypeMadeListVersion = 1;
const int CurrentIncursionMadeListVersion = 1;

// Linux XP2 RVA 0x2a9e540
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::GossipTypeCountList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    saveTo.operator<<(readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e570
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::GossipTypeCountList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    loadFrom.operator>>(writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e5a0
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::GossipTypeCountList& readFrom) {
    saveTo.operator<<(Serialization::CurrentGossipTypeCountListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9e620
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::GossipTypeCountList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::GossipTypeCountList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e6a0
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::OldPromiseTypeMadeList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    Serialization::operator<<(saveTo, readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e6d0
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::OldPromiseTypeMadeList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    Serialization::operator>>(loadFrom, writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e700
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::OldPromiseTypeMadeList& readFrom) {
    saveTo.operator<<(Serialization::CurrentOldPromiseTypeMadeListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9e780
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::OldPromiseTypeMadeList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::OldPromiseTypeMadeList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e800
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::PromiseTypeMadeList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    Serialization::operator<<(saveTo, readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e830
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::PromiseTypeMadeList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    Serialization::operator>>(loadFrom, writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e860
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::PromiseTypeMadeList& readFrom) {
    saveTo.operator<<(Serialization::CurrentPromiseTypeMadeListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9e8e0
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::PromiseTypeMadeList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::PromiseTypeMadeList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e960
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::IncursionMadeList::value_type& readFrom) {
    Serialization::operator<<(saveTo, readFrom.first);
    Serialization::operator<<(saveTo, readFrom.second);
    return saveTo;
}

// Linux XP2 RVA 0x2a9e990
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::IncursionMadeList::value_type& writeTo) {
    Serialization::operator>>(loadFrom, writeTo.first);
    Serialization::operator>>(loadFrom, writeTo.second);
    return loadFrom;
}

// Linux XP2 RVA 0x2a9e9c0
Serialization::OStream& operator<<(Serialization::OStream& saveTo,
    const GameCore::Player::IncursionMadeList& readFrom) {
    saveTo.operator<<(Serialization::CurrentIncursionMadeListVersion);
    const unsigned int count = readFrom.size();
    saveTo.operator<<(count);
    auto current = readFrom.begin();
    const auto end = readFrom.end();
    while (current != end) {
        Serialization::operator<<(saveTo, *current);
        ++current;
    }
    return saveTo;
}

// Linux XP2 RVA 0x2a9ea40
Serialization::IStream& operator>>(Serialization::IStream& loadFrom,
    GameCore::Player::IncursionMadeList& writeTo) {
    int version;
    loadFrom.operator>>(version);
    unsigned int count;
    loadFrom.operator>>(count);
    while (count--) {
        GameCore::Player::IncursionMadeList::value_type value;
        Serialization::operator>>(loadFrom, value);
        writeTo.insert(value);
    }
    return loadFrom;
}

} // namespace Serialization
