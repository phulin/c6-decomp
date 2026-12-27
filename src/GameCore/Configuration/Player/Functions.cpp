#include "GameCore/Configuration/Player/Functions.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "au/GameCore/Configuration/Player/Functions.cpp.h"

namespace Data {
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ec380
::Serialization::IStream& operator>>(::Serialization::IStream& stream, Instance& value) {
    stream >> *value.m_pkVariants;
    return stream;
}

} // namespace GameCore::Configuration::Player
