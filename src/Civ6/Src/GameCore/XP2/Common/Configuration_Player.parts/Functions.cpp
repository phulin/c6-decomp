#include "Reconstruction/inc/GameCore/Configuration/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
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
