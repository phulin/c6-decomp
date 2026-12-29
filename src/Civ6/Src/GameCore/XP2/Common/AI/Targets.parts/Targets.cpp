#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Targets.cpp.h"

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream&, const eastl::map<Key, Value>&);

template<class Key, class Value>
IStream& operator>>(IStream&, eastl::map<Key, Value>&);

template<class T, T Bits>
IStream& operator>>(IStream&, ::Types::StaticBitField<T, Bits>&);

// Linux XP2 RVA 0x21a79c0
OStream& operator<<(OStream& stream, const GameCore::AI::Targets& value) {
    const int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_desiredTargets;
    stream << value.m_newWarStarted;
    stream << value.m_knowledgeBase;
    stream << value.m_operationStartPoints;
    stream << value.m_releaseTurn;
    stream << value.m_mapAreaVisibility;
    stream << value.m_mapVisibility;
    stream << value.m_targets;
    return stream;
}

// Linux XP2 RVA 0x21a7a80
IStream& operator>>(IStream& stream, GameCore::AI::Targets& value) {
    int version;
    stream >> version;
    int owner;
    stream >> owner;
    value.m_player = &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    value.m_prioritizeUnits = value.m_player->IsBarbarian()
        ? &GameCore::AI::Targets::PrioritizeUnitsNearCamps
        : &GameCore::AI::Targets::PrioritizeUnitsNearMyCities;
    if (version <= 2) {
        // SetBit reads the old word even though this field is discarded.
        ::Types::StaticBitField<int, 16> tempField;
        stream >> tempField;
        value.m_desiredTargets.Reset(true);
    } else {
        stream >> value.m_desiredTargets;
    }
    ReadVersioned(stream, value.m_newWarStarted, version, 4, false);
    stream >> value.m_knowledgeBase;
    stream >> value.m_operationStartPoints;
    stream >> value.m_releaseTurn;
    stream >> value.m_mapAreaVisibility;
    stream >> value.m_mapVisibility;
    ReadVersioned(stream, value.m_targets.edit(), version, 2, value.m_targets.edit());
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization
