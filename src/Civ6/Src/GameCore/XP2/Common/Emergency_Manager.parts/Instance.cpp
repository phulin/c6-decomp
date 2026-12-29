#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Emergency/Instance.cpp.h"

namespace Serialization {

static const int InstanceCurrentVersion = 10;

// Linux XP2 RVA 0x2929f00
OStream& operator<<(OStream& stream, const GameCore::Emergency::Instance& value) {
    stream << InstanceCurrentVersion;
    stream << value.eTarget;
    stream << value.eEmergencyType;
    stream << value.iStartingTurn;
    stream << value.iEndingTurn;
    stream << value.bComplete;
    stream << value.bExpired;
    stream << value.m_Members;
    stream << value.m_Data;
    stream << value.m_Success;
    stream << static_cast<unsigned int>(value.m_DataType);
    stream << value.m_InviteesLooked;
    stream << value.m_sStringData;
    stream << value.bForceTargetWin;
    stream << value.m_PlayerScores;
    return stream;
}

// Linux XP2 RVA 0x2929fe0
IStream& operator>>(IStream& stream, GameCore::Emergency::Instance& value) {
    int iVersion;
    stream >> iVersion;
    const auto& kEmergencyDefinitions = GameCore::Definitions::GetEmergencyAllianceDefinitions();
    stream >> value.eTarget;
    stream >> value.eEmergencyType;
    stream >> value.iStartingTurn;
    ReadVersioned(stream, value.iEndingTurn, iVersion, 4, value.iStartingTurn);
    stream >> value.bComplete;
    stream >> value.bExpired;
    if (iVersion <= 4) {
        bool randomBool;
        stream >> randomBool;
    }
    stream >> value.m_Members;
    stream >> value.m_Data;
    stream >> value.m_Success;
    uint32 tempdude;
    stream >> tempdude;
    value.m_DataType = static_cast<GameCore::Emergency::Instance::DataTypes>(tempdude);
    if (iVersion >= 2 && iVersion <= 8) {
        ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > tempPlayerVec;
        stream >> tempPlayerVec;
    }
    value.m_InviteesLooked.clear();
    ReadVersioned(stream, value.m_InviteesLooked, iVersion, 3, value.m_InviteesLooked);
    value.m_sStringData.clear();
    ReadVersioned(stream, value.m_sStringData, iVersion, 6, value.m_sStringData);
    if (iVersion >= 7 && iVersion <= 8) {
        int tempInt;
        ReadVersioned(stream, tempInt, iVersion, 7, 0);
    }
    ReadVersioned(stream, value.bForceTargetWin, iVersion, 8, false);
    value.m_PlayerScores.clear();
    value.m_PlayerScores.resize(0x40, 0);
    ReadVersioned(stream, value.m_PlayerScores, iVersion, 10, value.m_PlayerScores);
    return stream;
}

} // namespace Serialization
