#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Player/HeroClaimData.hpp"
#include "GameCore/Player/HeroDiscoveryWeightData.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Player/Heroes.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Heroes = 6;

// Linux XP2 RVA 0x269b4c0
OStream& operator<<(OStream& stream, const GameCore::Player::HeroDiscoveryWeightData& value) {
    stream << CurrentVersion_Player_Heroes;
    stream << value.m_eHeroClass;
    stream << value.m_iWeight;
    return stream;
}

// Linux XP2 RVA 0x269b500
IStream& operator>>(IStream& stream, GameCore::Player::HeroDiscoveryWeightData& value) {
    int version;
    stream >> version;
    stream >> value.m_eHeroClass;
    stream >> value.m_iWeight;
    return stream;
}

// Linux XP2 RVA 0x269b540
OStream& operator<<(OStream& stream, const GameCore::Player::HeroClaimData& value) {
    stream << CurrentVersion_Player_Heroes;
    stream << value.m_eHeroClass;
    stream << value.m_eClaimEra;
    stream << value.m_iClaimTurn;
    stream << value.m_eLastAppearanceEra;
    return stream;
}

// Linux XP2 RVA 0x269b310
OStream& operator<<(OStream& stream, const GameCore::Player::Heroes& value) {
    stream << CurrentVersion_Player_Heroes;
    WriteIndexHashArray(stream, value.m_abHeroesDiscovered.get().data(),
                        GameCore::Definitions::GetHeroClassDefinitions());
    stream << value.m_iGoodyHutDiscoveryChance;
    stream << value.m_aiPlayerInfluenceChances;
    stream << value.m_aiPlayerSuzerainCount;
    stream << value.m_aeHeroDiscoveryOrder;
    stream << value.m_aeHeroClaims;
    return stream;
}

// Linux XP2 RVA 0x269b3a0
IStream& operator>>(IStream& stream, GameCore::Player::Heroes& value) {
    int version;
    stream >> version;
    ReadIndexHashArray(stream, value.m_abHeroesDiscovered.edit().data(),
                       GameCore::Definitions::GetHeroClassDefinitions());
    stream >> value.m_iGoodyHutDiscoveryChance;
    ReadVersioned(stream, value.m_aiPlayerInfluenceChances.edit(), version, 2, value.m_aiPlayerInfluenceChances.get());
    ReadVersioned(stream, value.m_aiPlayerSuzerainCount.edit(), version, 4, value.m_aiPlayerSuzerainCount.get());
    ReadVersioned(stream, value.m_aeHeroDiscoveryOrder.edit(), version, 3, value.m_aeHeroDiscoveryOrder.get());
    ReadVersioned(stream, value.m_aeHeroClaims.edit(), version, 5, value.m_aeHeroClaims.get());
    return stream;
}

} // namespace Serialization
