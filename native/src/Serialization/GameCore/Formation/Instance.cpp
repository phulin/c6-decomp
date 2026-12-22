#include "FAutoVariableAccess.inl"
#include "GameCore/Formation/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x293b440
OStream& operator<<(OStream& stream, const GameCore::Formation::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_eOwner;
    stream << value.m_xMovesRemaining;
    EnumToStream(stream, value.m_eDomain);
    stream << value.m_bIsEmbarked;
    stream << value.m_bCanEmbark;
    stream << value.m_bCanAttack;
    stream << value.m_bIsRangedCombat;
    stream << value.m_bCanCapture;
    stream << value.m_bHasMoved;
    stream << value.m_bHasMovedIntoZOC;
    stream << value.m_bIgnoresZOC;
    stream << value.m_kLastPath;
    stream << value.m_kLastPathCacheLocation;
    stream << value.m_kUnitIDList;
    return stream;
}

} // namespace Serialization
