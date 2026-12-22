#include "GameCore/Game/DiplomaticRelations.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 16;

// Linux XP2 RVA 0x29807b0
OStream& operator<<(OStream& stream, const GameCore::Game::DiplomaticRelations& value) {
    stream << CurrentVersion;
    stream << value.m_maxNumPlayers;
    stream << value.m_hasMet;
    stream << value.m_hasDeclaredFriendship;
    stream << value.m_isPermanentlyAllied;
    stream << value.m_isInDefensivePact;
    stream << value.m_researchAgreementTech;
    stream << value.m_atWar;
    stream << value.m_warInitiator;
    stream << value.m_jointWarTarget;
    stream << value.m_alliesShareVis;
    stream << value.m_TypeofAlliance;
    stream << value.m_SharesSuzerain;
    stream << value.m_AmountOfAlliance;
    stream << value.m_numGrievances;
    stream << value.m_grievanceHolder;
    stream << value.m_TensionScore;
    stream << value.m_GrievanceLog;
    return stream;
}

} // namespace Serialization
