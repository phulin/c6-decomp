#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/CivilizationTrait.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/IInstance.hpp"

namespace GameCore::Definition {

template<class T>
DefinitionCollectionWithTypeIndex<T>::DefinitionCollectionWithTypeIndex(const DefinitionCollectionWithTypeIndex&) = default;
template DefinitionCollectionWithTypeIndex<UnitAbility>::DefinitionCollectionWithTypeIndex(
    const DefinitionCollectionWithTypeIndex<UnitAbility>&);

// Linux XP2 RVA 0x263d680
uint32 CivilizationTrait::GetTraitTypeHash() const { return m_TraitTypeHash; }

// Linux XP2 RVA 0x263d6a0
uint32 CivilizationTrait::GetCivilizationTypeHash() const { return m_CivilizationTypeHash; }

// Linux XP2 RVA 0x265b330
uint32 HeroClassUnitCommand::GetUnitCommandTypeHash() const { return m_UnitCommandTypeHash; }

// Linux XP2 RVA 0x265b340
const HeroClass* HeroClassUnitCommand::GetHeroClassReference() const { return m_HeroClassReference; }

// Linux XP2 RVA 0x265b350
GameCore::Optional<bool> HeroClassUnitCommand::IsPassive() const { return m_Passive; }

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2166b00
int GameCore::Map::Hexspace::PlotXToX(const PlotCoord& coord) {
    return coord.x - (coord.y < 0 ? (coord.y - 1) / 2 : coord.y >> 1);
}

// Linux XP2 RVA 0x27f8e50
const char* GameCore::Cache::System::EventStream::IComponentManager::GetName() const {
    return "Undefined";
}

// Linux XP2 RVA 0x2bd3e00
void GameCore::Rules::IInstance::InitializePostLoad() {}
