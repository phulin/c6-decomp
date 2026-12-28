#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/District/AppealYieldChange.cpp.h"

namespace Serialization {

static const int CurrentVersion_District_AppealYieldChange = 15;

// Linux XP2 RVA 0x291ccd0
OStream& operator<<(OStream& stream, const GameCore::District::AppealYieldChange& value) {
    stream << CurrentVersion_District_AppealYieldChange;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eYield), GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iRequiredAppeal;
    stream << value.m_iYieldChange;
    return stream;
}

// Linux XP2 RVA 0x291cd20
IStream& operator>>(IStream& stream, GameCore::District::AppealYieldChange& value) {
    int version;
    stream >> version;
    value.m_eYield = static_cast<GameCore::YieldTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetYieldDefinitions()));
    stream >> value.m_iRequiredAppeal;
    stream >> value.m_iYieldChange;
    return stream;
}

} // namespace Serialization
