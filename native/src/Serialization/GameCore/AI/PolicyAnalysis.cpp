#include "GameCore/AI/PolicyAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2028680
OStream& operator<<(OStream& stream, const GameCore::AI::PolicyAnalysis& value) {
    const unsigned int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_policy),
                     GameCore::Definitions::GetPolicyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_slotType),
                     GameCore::Definitions::GetGovernmentSlotDefinitions());
    stream << value.m_darkAgePolicy;
    stream << value.m_goldenAgePolicy;
    stream << value.m_minEraChronology;
    stream << value.m_maxEraChronology;
    stream << value.m_value;
    return stream;
}

} // namespace Serialization
