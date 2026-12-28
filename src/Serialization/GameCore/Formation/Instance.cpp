#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Formation/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Formation_Instance = 1;

// Linux XP2 RVA 0x293b440
OStream& operator<<(OStream& stream, const GameCore::Formation::Instance& value) {
    stream << CurrentVersion_Formation_Instance;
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

// Linux XP2 RVA 0x293b560
IStream& operator>>(IStream& loadFrom, GameCore::Formation::Instance& writeTo) {
    int version;
    loadFrom >> version;
    loadFrom >> writeTo.m_id;
    loadFrom >> writeTo.m_kLocation;
    loadFrom >> writeTo.m_eOwner;
    loadFrom >> writeTo.m_xMovesRemaining;
    EnumFromStream(loadFrom, writeTo.m_eDomain.edit());
    loadFrom >> writeTo.m_bIsEmbarked;
    loadFrom >> writeTo.m_bCanEmbark;
    loadFrom >> writeTo.m_bCanAttack;
    loadFrom >> writeTo.m_bIsRangedCombat;
    loadFrom >> writeTo.m_bCanCapture;
    loadFrom >> writeTo.m_bHasMoved;
    loadFrom >> writeTo.m_bHasMovedIntoZOC;
    loadFrom >> writeTo.m_bIgnoresZOC;
    loadFrom >> writeTo.m_kLastPath;
    loadFrom >> writeTo.m_kLastPathCacheLocation;
    loadFrom >> writeTo.m_kUnitIDList;
    writeTo.m_bEvaluatingOperation = false;
    writeTo.m_pPlayer = writeTo.m_eOwner != GameCore::PlayerTypes(-1)
        ? &GameCore::Context::Globals::GetPlayer(writeTo.m_eOwner.get())
        : nullptr;
    writeTo.m_syncArchive.SetID(writeTo.GetComponentID().GetBits());
    return loadFrom;
}

} // namespace Serialization
