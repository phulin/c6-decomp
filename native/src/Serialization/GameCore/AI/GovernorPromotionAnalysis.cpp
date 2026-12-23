#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x21159c0
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorPromotionAnalysis& value) {
    const int version = 2;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : GameCore::PlayerTypes{-1});
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_promotion),
                     GameCore::Definitions::GetGovernorPromotionDefinitions());
    stream << value.m_forGovernors;
    stream << value.m_value;
    return stream;
}

} // namespace Serialization
