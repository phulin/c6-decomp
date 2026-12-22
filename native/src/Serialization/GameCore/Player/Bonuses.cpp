#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2a562e0
OStream& operator<<(OStream& stream, const GameCore::Player::Bonuses& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, &value.m_iFlatBonuses.get().front(),
                        GameCore::Definitions::GetGovernmentBonusNameDefinitions());
    return stream;
}

} // namespace Serialization
