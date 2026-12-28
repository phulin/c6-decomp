#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/NameManager.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Player/NameManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_NameManager = 2;

// Linux XP2 RVA 0x2b54eb0
OStream& operator<<(OStream& stream, const GameCore::Player::NameManager& value) {
    stream << CurrentVersion_Player_NameManager;
    const auto& usage = value.m_aiCitizenNameUsageCount.get();
    stream << static_cast<unsigned>(usage.size());
    WriteArray(stream, &usage.front(), usage.size());
    return stream;
}

// Linux XP2 RVA 0x2b54f20
IStream& operator>>(IStream& stream, GameCore::Player::NameManager& value) {
    value.m_aiCitizenNameUsageCount.edit().clear();
    int version = 0;
    stream >> version;
    int count = 0;
    if (version == 1) {
        stream >> count;
        ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>> oldUsage;
        oldUsage.push_back_copy(0, count);
        ReadArray(stream, &oldUsage.front(), count);
    }
    stream >> count;
    value.m_aiCitizenNameUsageCount.edit().push_back_copy(0, count);
    ReadArray(stream, &value.m_aiCitizenNameUsageCount.edit().front(), count);
    value.PadNameUsageCount();
    return stream;
}

} // namespace Serialization
