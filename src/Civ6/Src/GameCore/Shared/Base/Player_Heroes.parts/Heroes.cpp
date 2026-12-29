#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
