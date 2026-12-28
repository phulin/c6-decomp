#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Game/HeroesManager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_HeroesManager = 3;

// Linux XP2 RVA 0x2654a30
OStream& operator<<(OStream& stream, const GameCore::Game::HeroesManager& value) {
    stream << CurrentVersion_Game_HeroesManager;
    WriteIndexHashArray(stream, value.m_abHeroClaimPlayers.get().data(),
                        GameCore::Definitions::GetHeroClassDefinitions());
    WriteIndexHashArray(stream, value.m_abValidHeroClasses.get().data(),
                        GameCore::Definitions::GetHeroClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2654aa0
IStream& operator>>(IStream& stream, GameCore::Game::HeroesManager& value) {
    int version;
    stream >> version;
    ReadIndexHashArrayVersioned(stream, value.m_abHeroClaimPlayers.edit().data(),
                                 GameCore::Definitions::GetHeroClassDefinitions(), version, 2, -1);
    ReadIndexHashArrayVersioned(stream, value.m_abValidHeroClasses.edit().data(),
                                 GameCore::Definitions::GetHeroClassDefinitions(), version, 3, true);
    return stream;
}

} // namespace Serialization
