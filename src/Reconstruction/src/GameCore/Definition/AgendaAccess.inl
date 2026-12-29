#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x29fbb00
inline const AgendaReferenceCollection& AgendaTag::GetRandomAgendaCollection() const {
    return m_RandomAgendaCollection;
}

// Linux XP2 RVA 0x29fbb30
inline const RandomAgendaReferenceCollection& Agenda::GetRandomAgendaCollection() const {
    return m_RandomAgendaCollection;
}

// Linux XP2 RVA 0x29fbb60
inline int32 RandomAgenda::GetGameLimit() const {
    return m_GameLimit;
}

// Linux XP2 RVA 0x29fbbe0
inline uint32 RandomAgenda::GetAgendaTypeHash() const {
    return m_AgendaTypeHash;
}

// Linux XP2 RVA 0x29fbbf0
inline bool RandomAgenda_XP2::IsRequiresReligion() const {
    return m_RequiresReligion;
}

// Linux XP2 RVA 0x29fbc40
inline const AgendaPreferredLeaderReferenceCollection& Leader::GetPreferredAgendaCollection() const {
    return m_PreferredAgendaCollection;
}

// Linux XP2 RVA 0x29fbc80
inline const Agenda* RandomAgenda::GetAgendaReference() const {
    return m_AgendaReference;
}

// Linux XP2 RVA 0x21040b0
inline uint32 Agenda::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x29fbc70
inline const RandomAgenda* AgendaPreferredLeader::GetRandomAgendaReference() const {
    return m_RandomAgendaReference;
}

// Linux XP2 RVA 0x29fbcb0
inline int32 AgendaPreferredLeader::GetPercentageChance() const {
    return m_PercentageChance;
}

// Linux XP2 RVA 0x29fbce0
inline uint32 RandomAgenda::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition
