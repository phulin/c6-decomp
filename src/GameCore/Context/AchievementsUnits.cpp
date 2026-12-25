#include "EASTL/string.h"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Achievements.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/IAchievements1.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include <cstring>
#include <functional>

namespace Platform {
int strcmp(const char*, const char*);
int strncmp(const char*, const char*, std::size_t);
}

// Achievements for units, heroes, Great People and combat.
namespace GameCore::Context {

// Linux XP2 RVA 0x28f1210
void Achievements::OnUnitPromotionEarned(const Unit::Instance* unit, UnitPromotionTypes) {
    const auto warriorMonk = Definitions::GetUnitDefinitions().FindIndex("UNIT_WARRIOR_MONK");
    if (warriorMonk != -1 && static_cast<int>(unit->GetType()) == warriorMonk && unit->GetExperience().GetLevel() >= 4) {
        UnlockAchievement(unit->GetOwner(), "DLC6_ACHIEVEMENT_07");
    }
}

// Linux XP2 RVA 0x28f1280
void Achievements::OnUnitReligiousHeal(const Unit::Instance* unit, int numUnitsHealed) {
    if (numUnitsHealed < 7) return;
    const auto guru = Definitions::GetUnitDefinitions().FindIndex("UNIT_GURU");
    if (guru != -1 && static_cast<int>(unit->GetType()) == guru) {
        UnlockAchievement(unit->GetOwner(), "DLC6_ACHIEVEMENT_08");
    }
}

// Linux XP2 RVA 0x28f1500
void Achievements::OnHeroCreated(Unit::Instance* pkUnit, HeroClassTypes eHeroClass) {
    if (!pkUnit || eHeroClass == HeroClassTypes::NO_HERO_CLASS || !CanUnlockAchievements()) return;
    const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumUnitsConstructed(pkUnit->GetType()) >= 5) {
        UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_05");
    }
    const auto& eras = Definitions::GetEraDefinitions();
    const auto industrialHash = Utilities::MakeHash("ERA_INDUSTRIAL");
    const auto* industrial = eras.Find(industrialHash);
    if (industrial && player.GetStats().GetNumUnitsConstructed(pkUnit->GetType()) > 0) {
        const auto currentType = Game::Eras::Get().GetCurrentEra();
        const auto* current = eras.At(static_cast<uint>(currentType));
        if (current && current->GetChronologyIndex() > industrial->GetChronologyIndex()) {
            UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_06");
        }
    }
    const auto& heroes = Game::HeroesManager::Get();
    const auto& heroClasses = Definitions::GetHeroClassDefinitions();
    auto* engine = Globals::GetEngineUtility();
    auto* achievements = engine->GetAchievements();
    uint claimedEver = 0;
    if (engine && achievements) {
        uint claimedNow = 0;
        for (const auto* heroClass : heroClasses) {
            const auto type = static_cast<HeroClassTypes>(heroClass->GetCollectionIndex());
            if (type == HeroClassTypes::NO_HERO_CLASS) continue;
            int claims = 0;
            eastl::string stat;
            stat.sprintf("STK4_STATS_ACHIEVEMENT_03_%d", heroClass->GetCollectionIndex());
            achievements->GetStat(stat.c_str(), claims);
            bool claimed;
            if (heroes.GetHeroClaimPlayer(type) == player.GetID()) {
                ++claimedNow;
                if (claims == 0) {
                    achievements->SetStat(stat.c_str(), 1, true);
                    claimed = true;
                } else {
                    claimed = claims > 0;
                }
            } else {
                claimed = claims > 0;
            }
            claimedEver += claimed;
        }
        if (claimedNow >= 5) UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_07");
    }
    if (claimedEver >= heroClasses.GetCount()) UnlockAchievement(pkUnit->GetOwner(), "STK4_ACHIEVEMENT_03");
}

// Linux XP2 RVA 0x28f1ab0
void Achievements::OnUnitTakeDefenseDamage(const Unit::Instance*, PlayerTypes ePlayer, int iDamage) {
    if (CanUnlockAchievements() && iDamage >= 50) UnlockAchievement(ePlayer, "STK6_ACHIEVEMENT_05");
}

// Linux XP2 RVA 0x28f89f0
void Achievements::OnGreatPersonActivated(Unit::Instance* pkUnit, GreatPersonIndividualTypes eIndividual) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit && pkUnit->GetOwner() == Globals::GetLocalPlayer()) {
        const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
        const auto civilizationType = player.GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization) {
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_GRAN_COLOMBIA") == 0) {
                const auto* person = Definitions::GetGreatPersonIndividualDefinitions().Find(
                    static_cast<uint>(eIndividual));
                if (person && Platform::strcmp(person->GetGreatPersonClassType(),
                                               "GREAT_PERSON_CLASS_COMANDANTE_GENERAL") == 0) {
                    auto* engine = Globals::GetEngineUtility();
                    auto* achievements = engine ? engine->GetAchievements() : nullptr;
                    if (achievements) {
                        static const char* pCommandantes[] = {
                            "JOSE_DE_SUCRE", "PAULA_SANTANDER", "ANTONIO_PAEZ", "URDANETA", "MARINO",
                            "MACGREGOR",     "PIAR",            "NARINO",       "MONTILLA", "RIBAS",
                        };
                        uint activated = 0;
                        bool isNew = false;
                        int index = 0;
                        for (const char* commandante : pCommandantes) {
                            int count = 0;
                            eastl::string stat;
                            eastl::string name;
                            name.sprintf("GREAT_PERSON_INDIVIDUAL_COMMANDANTE_%s", commandante);
                            stat.sprintf("STK1_STATS_ACHIEVEMENT_04_%d", index);
                            achievements->GetStat(stat.c_str(), count);
                            bool used;
                            if (Platform::strcmp(person->GetGreatPersonIndividualType(), name.c_str()) == 0) {
                                if (count == 0) {
                                    isNew = true;
                                    achievements->SetStat(stat.c_str(), 1, true);
                                }
                                used = true;
                            } else {
                                used = count > 0;
                            }
                            activated += used;
                            ++index;
                        }
                        if (isNew) achievements->ShowProgress("STK1_ACHIEVEMENT_04", activated, 10);
                        if (activated >= 10) UnlockAchievement(pkUnit->GetOwner(), "STK1_ACHIEVEMENT_04");
                    }
                }
            }
            if (Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SUMERIA") == 0) {
                int writings = 0;
                bool ownsWriting = false;
                for (const auto& entry : Game::Culture::Get().GetGreatWorks()) {
                    const Game::GreatWork work = entry;
                    const auto* definition = Definitions::GetGreatWorkDefinitions().At(static_cast<uint>(work.m_eType));
                    if (Platform::strcmp(definition->GetGreatWorkObjectType(), "GREATWORKOBJECT_WRITING") == 0) {
                        if (++writings > 1) break;
                        if (work.m_ePlayer == pkUnit->GetOwner()) ownsWriting = true;
                    }
                }
                if (writings == 1 && ownsWriting) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_3_22");
            }
        }
    }
    const auto* person = Definitions::GetGreatPersonIndividualDefinitions().Find(static_cast<uint>(eIndividual));
    if (!person) return;
    if (Platform::strcmp(person->GetGreatPersonIndividualType(), "GREAT_PERSON_INDIVIDUAL_CHARLES_DARWIN") == 0) {
        bool nearGalapagos = false;
        const auto* map = Globals::GetMap();
        const auto galapagosHash = Utilities::MakeHash("FEATURE_GALAPAGOS");
        const auto* galapagos = Definitions::GetFeatureDefinitions().Find(galapagosHash);
        if (galapagos) {
            const auto galapagosType = static_cast<FeatureTypes>(galapagos->GetCollectionIndex());
            map->IterateNeighbors(pkUnit->GetPlot(), 1,
                                  [&nearGalapagos, galapagosType](const Map::Plot::Instance* plot) {
                                      if (plot) nearGalapagos |= plot->GetFeatureType() == galapagosType;
                                  });
            if (nearGalapagos) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_3_23");
        }
        m_bDarwin = true;
    }
    if (Platform::strcmp(person->GetGreatPersonIndividualType(), "GREAT_PERSON_INDIVIDUAL_ISAAC_NEWTON") == 0) {
        m_bNewton = true;
    }
    if (Platform::strcmp(person->GetGreatPersonIndividualType(), "GREAT_PERSON_INDIVIDUAL_LEONARDO_DA_VINCI") == 0) {
        const auto* city = City::CManager::GetCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
        if (std::strcmp(city->GetName(), "LOC_CITY_NAME_NEW_YORK") == 0) {
            const auto sewerHash = Utilities::MakeHash("BUILDING_SEWER");
            if (Definitions::GetBuildingDefinitions().Find(sewerHash)) {
                bool hasDonatello = false;
                bool hasMichelangelo = false;
                City::GreatWorkBuildingArray buildings = city->GetBuildings().GetGreatWorkBuildings();
                for (auto& building : buildings) {
                    for (auto& slot : building.m_kSlots) {
                        if (static_cast<int>(slot.m_eGreatWorkIndex) == -1) continue;
                        const auto& name = Game::Culture::Get().GetGreatWorks()[static_cast<int>(slot.m_eGreatWorkIndex)].m_szGreatPersonName;
                        if (name == "LOC_GREAT_PERSON_INDIVIDUAL_DONATELLO_NAME") {
                            hasDonatello = true;
                        } else if (name == "LOC_GREAT_PERSON_INDIVIDUAL_MICHELANGELO_NAME") {
                            hasMichelangelo = true;
                        }
                    }
                }
                if (hasDonatello && hasMichelangelo) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_8");
            }
        }
    }
}

// Linux XP2 RVA 0x28fa0f0
void Achievements::OnUnitFormationChanged(const Unit::Instance* pUnit) {
    if (!CanUnlockAchievements()) return;
    const auto* formation = pUnit->GetFormation();
    if (formation && formation->GetUnitCount() >= 2) UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_4_13");
}

// Linux XP2 RVA 0x28fa150
void Achievements::OnUnitSacrificed(const Unit::Instance* pUnit, const Unit::Instance* pSoothsayer) {
    const auto& promotions = Definitions::GetUnitPromotionDefinitions();
    const auto* messenger = promotions.Find("PROMOTION_SOOTHSAYER_MESSENGER");
    const auto* inquisitor = promotions.Find("PROMOTION_SOOTHSAYER_INQUISITOR");
    const auto* zealot = promotions.Find("PROMOTION_SOOTHSAYER_ZEALOT");
    if (messenger && inquisitor && zealot &&
        pSoothsayer->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(messenger->GetCollectionIndex())) &&
        pSoothsayer->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(inquisitor->GetCollectionIndex())) &&
        pSoothsayer->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(zealot->GetCollectionIndex()))) {
        const auto* robot = Definitions::GetUnitDefinitions().Find(Utilities::MakeHash("UNIT_GIANT_DEATH_ROBOT"));
        if (!robot || static_cast<UnitTypes>(robot->GetCollectionIndex()) != pUnit->GetType()) return;
        const auto* antiAir = promotions.Find("PROMOTION_GDR_AA_DEFENSE");
        const auto* siegeLaser = promotions.Find("PROMOTION_GDR_SIEGE_LASER");
        const auto* movement = promotions.Find("PROMOTION_GDR_BONUS_MOVEMENT");
        const auto* armor = promotions.Find("PROMOTION_GDR_ARMOR_UPGRADE");
        if (antiAir && siegeLaser && movement && armor &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(antiAir->GetCollectionIndex())) &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(siegeLaser->GetCollectionIndex())) &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(movement->GetCollectionIndex())) &&
            pUnit->GetExperience().HasPromotion(static_cast<UnitPromotionTypes>(armor->GetCollectionIndex()))) {
            UnlockAchievement(pSoothsayer->GetOwner(), "STK1_ACHIEVEMENT_07");
        }
    }
}

// Linux XP2 RVA 0x28fa3c0
void Achievements::OnContaminationCleared(Unit::Instance* pUnit, const Map::Plot::Instance*, Player::Instance& pkPlayer) {
    if (!CanUnlockAchievements()) return;
    const auto civilizationType = pkPlayer.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ROME") == 0) {
        const auto legionHash = Utilities::MakeHash("UNIT_ROMAN_LEGION");
        const auto* legion = Definitions::GetUnitDefinitions().Find(legionHash);
        if (legion && static_cast<UnitTypes>(legion->GetCollectionIndex()) == pUnit->GetType()) {
            UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_18");
        }
    }
}

// Linux XP2 RVA 0x28fa530
void Achievements::OnUnitCreated(Unit::Instance* pUnit, const City::Instance*) {
    if (!CanUnlockAchievements()) return;
    if (pUnit->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(pUnit->GetOwner());
    const auto civilizationType = player.GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    const auto owner = pUnit->GetOwner();
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pUnit->GetType()));
    if (definition && Platform::strncmp(definition->GetTypeName(), "UNIT_GREAT_", 11) != 0) {
        ++m_aiUnitsTrained[static_cast<int>(owner)];
    }
    if (IsRuleset("RULESET_SCENARIO_BLACKDEATH")) {
        const auto doctorHash = Utilities::MakeHash("UNIT_PLAGUE_DOCTOR");
        const auto* doctor = Definitions::GetUnitDefinitions().Find(doctorHash);
        if (doctor && static_cast<UnitTypes>(doctor->GetCollectionIndex()) == pUnit->GetType()) {
            ++m_aiPlagueDoctorsTrained[static_cast<int>(owner)];
            if (m_aiPlagueDoctorsTrained[static_cast<int>(owner)] >= 25) {
                UnlockAchievement(pUnit->GetOwner(), "VSV_ACHIEVEMENT_42");
            }
        }
    }
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_SCYTHIA") == 0) {
        const auto archerHash = Utilities::MakeHash("UNIT_SCYTHIAN_HORSE_ARCHER");
        const auto* archer = Definitions::GetUnitDefinitions().Find(archerHash);
        if (archer) {
            const auto archerType = static_cast<UnitTypes>(archer->GetCollectionIndex());
            if (archerType == pUnit->GetType() &&
                player.GetStats().GetNumUnitsOfType(archerType, static_cast<MilitaryFormationTypes>(0), false, false) >= 10) {
                UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_20");
            }
        }
    }
    if (player.GetStats().GetNumArmy() > 0 && player.GetStats().GetNumArmada() >= 2) {
        UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_24");
    }
}

// Linux XP2 RVA 0x28fa780
void Achievements::OnUnitCreatedInCity(Unit::Instance* pUnit, const City::Instance* pkCity) {
    if (!CanUnlockAchievements() || !IsRegularGame()) return;
    if (pUnit->GetOwner() == PlayerTypes::NO_PLAYER || pkCity->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pUnit->GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (leader && Platform::strcmp(leader->GetLeaderType(), "LEADER_SHAKA") == 0 &&
        pUnit->GetMilitaryFormation() == static_cast<MilitaryFormationTypes>(1)) {
        const auto impiHash = Utilities::MakeHash("UNIT_ZULU_IMPI");
        const auto* impi = Definitions::GetUnitDefinitions().Find(impiHash);
        if (!impi) return;
        const auto impiType = static_cast<UnitTypes>(impi->GetCollectionIndex());
        if (pUnit->GetType() != impiType) return;
        const auto ikandaHash = Utilities::MakeHash("DISTRICT_IKANDA");
        const auto* ikanda = Definitions::GetDistrictDefinitions().Find(ikandaHash);
        if (!ikanda) return;
        const auto ikandaType = static_cast<DistrictTypes>(ikanda->GetCollectionIndex());
        if (pkCity->GetDistricts().HasDistrict(ikandaType, true, false)) {
            UnlockAchievement(pUnit->GetOwner(), "RAF_ACHIEVEMENT_18");
        }
    }
}

// Linux XP2 RVA 0x28fa910
void Achievements::OnUnitArmyFormed(const Unit::Instance* pkUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
    if (player.GetStats().GetNumArmy() > 0 && player.GetStats().GetNumArmada() >= 2) {
        UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_3_24");
    }
}

// Linux XP2 RVA 0x28faac0
void Achievements::OnUnitWMDStrike(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() == PlayerTypes::NO_PLAYER || eWMD == WMDTypes::NO_WMD) return;
    const auto* map = Globals::GetMap();
    const auto target = pkPlot->GetLocation();
    int wondersHit = 0;
    const int radius = Definitions::GetWMDDefinitions().At(static_cast<uint>(eWMD))->GetBlastRadius() + 1;
    ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 64, 51, 0>> plots;
    map->IterateNeighbors(target, radius, [map, radius, &target, &wondersHit](const Map::Plot::Instance* plot) {
        if (map->GetPlotDistance(target, plot->GetLocation()) > radius) return;
        if (plot->GetCityAttributes().GetWonderType() != BuildingTypes::NO_BUILDING &&
            plot->GetCityAttributes().IsWonderComplete()) {
            ++wondersHit;
        }
    });
    if (wondersHit >= 7) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_9");
    const auto* unitPlot = pkUnit->GetPlot();
    if (unitPlot && unitPlot->GetContinentType() != ContinentTypes::NO_CONTINENT) {
        const auto continentType = unitPlot->GetContinentType();
        const auto* continent = Definitions::GetContinentDefinitions().Find(static_cast<uint>(continentType));
        if (continent && Platform::strcmp(continent->GetContinentType(), "CONTINENT_NENA") == 0) {
            int balloons = 0;
            const auto& player = Globals::GetPlayer(pkUnit->GetOwner());
            for (auto unit = player.GetUnits().Begin(); unit != player.GetUnits().End(); ++unit) {
                const auto* plot = unit->GetPlot();
                if (!plot) continue;
                const auto type = plot->GetContinentType();
                if (type == ContinentTypes::NO_CONTINENT) continue;
                const auto* other = Definitions::GetContinentDefinitions().Find(static_cast<uint>(type));
                if (!other || Platform::strcmp(other->GetContinentType(), "CONTINENT_NENA") != 0) continue;
                const auto definitionType = unit->GetType();
                const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(definitionType));
                if (definition && Platform::strcmp(definition->GetUnitType(), "UNIT_OBSERVATION_BALLOON") == 0) {
                    ++balloons;
                }
            }
            if (balloons >= 9) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_7");
        }
    }
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkUnit->GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (leader && IsRegularGame() && Platform::strcmp(leader->GetLeaderType(), "LEADER_CHANDRAGUPTA") == 0) {
        UnlockAchievement(pkUnit->GetOwner(), "RAF_ACHIEVEMENT_16");
    }
}

// Linux XP2 RVA 0x28fae80
void Achievements::OnUnitNamed(Unit::Instance* pkUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) UnlockAchievement(pkUnit->GetOwner(), "NEW_ACHIEVEMENT_4_19");
}

// Linux XP2 RVA 0x28fafe0
void Achievements::OnUnitAirLifted(Unit::Instance* pUnit, const PlotCoord&) {
    if (!CanUnlockAchievements()) return;
    const auto* definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pUnit->GetType()));
    if (Platform::strcmp(definition->GetUnitType(), "UNIT_SLINGER") == 0 && pUnit->GetExperience().GetLevel() >= 3) {
        UnlockAchievement(pUnit->GetOwner(), "NEW_ACHIEVEMENT_3_9");
    }
}

// Linux XP2 RVA 0x28fb070
void Achievements::OnUnitDiscoveredVolcano(const Unit::Instance* pkUnit, int iPlotIndex) {
    if (!CanUnlockAchievements()) return;
    const auto volcano = Map::Feature::Manager::Edit().GetVolcanoType(iPlotIndex);
    const auto* ngauruhoe = Definitions::GetNamedVolcanoDefinitions().Find(Utilities::MakeHash("NAMED_VOLCANO_NGAURUHOE"));
    if (!ngauruhoe || static_cast<int>(volcano) != ngauruhoe->GetCollectionIndex()) return;
    const auto toaHash = Utilities::MakeHash("UNIT_MAORI_TOA");
    const auto* toa = Definitions::GetUnitDefinitions().Find(toaHash);
    if (toa && static_cast<UnitTypes>(toa->GetCollectionIndex()) == pkUnit->GetType()) {
        UnlockAchievement(pkUnit->GetOwner(), "VSV_ACHIEVEMENT_25");
    }
}

// Linux XP2 RVA 0x28fb140
void Achievements::OnUnitKilledInCombat(const Unit::Instance* pkUnit, const Unit::Instance* pkKiller) {
    if (!CanUnlockAchievements() || !pkUnit || !pkKiller) return;
    const auto& configuration = m_Context->GetConfiguration().GetPlayerConfiguration(
        static_cast<uint>(pkKiller->GetOwner()));
    const auto* leader = Definitions::GetLeaderDefinitions().Find(static_cast<uint>(configuration.GetLeaderTypeID()));
    if (leader && Platform::strcmp("LEADER_MATTHIAS_CORVINUS", leader->GetLeaderType()) == 0 &&
        configuration.IsHuman()) {
        const auto& killer = Globals::GetPlayer(pkKiller->GetOwner());
        if (killer.GetReligion().HasCreatedReligion()) {
            const auto religionType = killer.GetReligion().GetReligionTypeCreated();
            const auto* religion = Definitions::GetReligionDefinitions().Find(static_cast<uint>(religionType));
            if (Platform::strcmp(religion->GetReligionType(), "RELIGION_CATHOLICISM") == 0 ||
                Platform::strcmp(religion->GetReligionType(), "RELIGION_PROTESTANTISM") == 0) {
                const auto& killed = Globals::GetPlayer(pkUnit->GetOwner());
                if (killed.GetReligion().HasCreatedReligion()) {
                    const auto otherType = killed.GetReligion().GetReligionTypeCreated();
                    const auto* other = Definitions::GetReligionDefinitions().Find(static_cast<uint>(otherType));
                    if (Platform::strcmp(other->GetReligionType(), "RELIGION_CATHOLICISM") != 0 &&
                        Platform::strcmp(other->GetReligionType(), "RELIGION_PROTESTANTISM") != 0) {
                        UnlockAchievement(pkKiller->GetOwner(), "VSV_ACHIEVEMENT_23");
                    }
                }
            }
        }
    }
    const auto& killed = Globals::GetPlayer(pkUnit->GetOwner());
    const auto& killer = Globals::GetPlayer(pkKiller->GetOwner());
    if (killed.IsMajor() && killer.IsHuman() && killed.GetCapitalContinent() != killer.GetCapitalContinent()) {
        const auto* killerType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkKiller->GetType()));
        const auto* killedType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkUnit->GetType()));
        if (killerType && killedType &&
            Platform::strcmp(killerType->GetUnitType(), "UNIT_ETHIOPIAN_OROMO_CAVALRY") == 0 &&
            Platform::strcmp(killedType->GetUnitType(), "UNIT_INFANTRY") == 0) {
            UnlockAchievement(pkKiller->GetOwner(), "STK2_ACHIEVEMENT_02");
        }
    }
    if (leader && Platform::strcmp("LEADER_AMBIORIX", leader->GetLeaderType()) == 0 && configuration.IsHuman()) {
        Globals::GetPlayer(pkKiller->GetOwner());
        const auto* killerType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkKiller->GetType()));
        const auto* killedType = Definitions::GetUnitDefinitions().Find(static_cast<uint>(pkUnit->GetType()));
        if (killerType && killedType && Platform::strcmp(killerType->GetUnitType(), "UNIT_GAUL_GAESATAE") == 0 &&
            Platform::strcmp(killedType->GetUnitType(), "UNIT_TANK") == 0) {
            UnlockAchievement(pkKiller->GetOwner(), "STK3_ACHIEVEMENT_04");
        }
    }
    if (pkUnit->IsHero() && pkKiller->IsHero()) UnlockAchievement(pkKiller->GetOwner(), "STK4_ACHIEVEMENT_04");
    const auto* zombie = Definitions::GetUnitDefinitions().Find("UNIT_MODE_ZOMBIE");
    if (zombie && static_cast<UnitTypes>(zombie->GetCollectionIndex()) == pkUnit->GetType()) {
        int startPercent = 0;
        if (Globals::GetGame()->GetGameEndTurn() != 0) {
            startPercent = Globals::GetGame()->GetGameStartTurn() * 50 / Globals::GetGame()->GetGameEndTurn();
        }
        const auto deathsKey = Utilities::MakeHash("GAME_NUMBER_OF_ZOMBIE_DEATHS");
        const int deaths = m_Context->GetGame()->GetDynamicProperties().GetVariant(deathsKey);
        FixedPointT<8> scale(0.5f);
        scale = scale * FixedPointT<8>(100) / FixedPointT<8>(Globals::GetPlayerManager().GetWasEverAliveMajorsCount());
        const auto deathPercent = FixedPointT<8>(deaths).ScaleByPercentage(scale, nullptr);
        if (deathPercent.AsInt() + startPercent >= 50) UnlockAchievement(pkKiller->GetOwner(), "STK6_ACHIEVEMENT_04");
    }
}

// Linux XP2 RVA 0x28fdc40
void Achievements::OnCombatOccurred(const Combat::Results& res) {
    if (!CanUnlockAchievements()) return;
    const auto size = m_Context->GetConfiguration().GetMapConfiguration().GetMapSize();
    const auto* map = Definitions::GetMapDefinitions().Find(static_cast<uint>(size));
    if (map && Platform::strcmp(map->GetMapSizeType(), "MAPSIZE_STANDARD") == 0 &&
        res.GetVersusType() != CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT &&
        res.GetVersusType() != CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT &&
        res.GetVersusType() != CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION) {
        const auto* attacker = res.GetUnit(static_cast<Combat::CombatMemberTypes>(0));
        if (attacker) {
            const auto& player = Globals::GetPlayer(attacker->GetOwner());
            const auto civilizationType = player.GetCivilizationType();
            const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
            if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_AZTEC") == 0) {
                const int perLuxury = attacker->GetCombatModifiers().GetPerLuxuryAttackModifier();
                if (player.GetResources().GetNumOwnedLuxuries() * perLuxury >= 16) {
                    UnlockAchievement(player.GetID(), "NEW_ACHIEVEMENT_3_5");
                }
            }
        }
    }
    if (res.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT) {
        const auto* attacker = res.GetUnit(static_cast<Combat::CombatMemberTypes>(0));
        if (!attacker) return;
        const auto* district = res.GetDistrict(static_cast<Combat::CombatMemberTypes>(1));
        if (!district) return;
        const auto definitionType = district->GetType();
        const auto* definition = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(definitionType));
        if (Platform::strcmp(definition->GetDistrictType(), "DISTRICT_CITY_CENTER") != 0) return;
        if (!district->HasMaxDamage()) return;
        const auto civilizationType = Globals::GetPlayer(attacker->GetOwner()).GetCivilizationType();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
        if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_ARABIA") == 0) {
            const auto mamlukHash = Utilities::MakeHash("UNIT_ARABIAN_MAMLUK");
            const auto* mamluk = Definitions::GetUnitDefinitions().Find(mamlukHash);
            if (mamluk && static_cast<UnitTypes>(mamluk->GetCollectionIndex()) == attacker->GetType()) {
                UnlockAchievement(attacker->GetOwner(), "NEW_ACHIEVEMENT_3_4");
            }
        }
    }
}

// Linux XP2 RVA 0x29001b0
void Achievements::OnCapturedUnitCoastalRaid(const Unit::Instance* pkCapturingUnit, const Unit::Instance* pkCapturedUnit) {
    if (!CanUnlockAchievements()) return;
    if (pkCapturingUnit->GetOwner() == PlayerTypes::NO_PLAYER || pkCapturedUnit->GetOwner() == PlayerTypes::NO_PLAYER) return;
    const auto civilizationType = Globals::GetPlayer(pkCapturingUnit->GetOwner()).GetCivilizationType();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civilizationType));
    if (civilization && Platform::strcmp(civilization->GetCivilizationType(), "CIVILIZATION_NORWAY") == 0) {
        const auto longshipHash = Utilities::MakeHash("UNIT_NORWEGIAN_LONGSHIP");
        const auto* longship = Definitions::GetUnitDefinitions().Find(longshipHash);
        if (!longship || static_cast<UnitTypes>(longship->GetCollectionIndex()) != pkCapturingUnit->GetType()) return;
        const auto settlerHash = Utilities::MakeHash("UNIT_SETTLER");
        const auto* settler = Definitions::GetUnitDefinitions().Find(settlerHash);
        if (settler && static_cast<UnitTypes>(settler->GetCollectionIndex()) == pkCapturedUnit->GetType()) {
            UnlockAchievement(pkCapturingUnit->GetOwner(), "NEW_ACHIEVEMENT_3_17");
        }
    }
}

// Linux XP2 RVA 0x29015b0
void Achievements::OnUnitTourismBomb(const Unit::Instance* pkUnit, const PlotCoord& plot, int, RockBandResultTypes) {
    if (!CanUnlockAchievements() || !Globals::GetMap()) return;
    const auto* target = Globals::GetMap()->GetPlot(plot);
    if (City::CManager::GetAttributes(target).GetOwningCity().IsValid()) {
        const auto* city = City::CManager::GetCity(City::CManager::GetAttributes(target).GetOwningCity());
        if (city && std::strcmp(city->GetName(), "LOC_CITY_NAME_CLEVELAND") == 0) {
            UnlockAchievement(pkUnit->GetOwner(), "VSV_ACHIEVEMENT_50");
        }
    }
    const auto* pa = Definitions::GetImprovementDefinitions().Find("IMPROVEMENT_MAORI_PA");
    const auto* unitPlot = pkUnit->GetPlot();
    if (pa && unitPlot) {
        const auto& map = unitPlot->GetMap();
        const auto paType = static_cast<ImprovementTypes>(pa->GetCollectionIndex());
        for (uint direction = 0; direction < 6; ++direction) {
            const auto* adjacent = map.GetAdjacentPlot(plot, static_cast<DirectionTypes>(direction));
            if (adjacent && adjacent->GetImprovementType() == paType) {
                UnlockAchievement(pkUnit->GetOwner(), "VSV_ACHIEVEMENT_17");
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2901a00
void Achievements::OnUnitMoved(Unit::Instance* pUnit, const PlotCoord& before, const PlotCoord& after) {
    if (!CanUnlockAchievements()) return;
    const auto* map = Globals::GetMap();
    const auto* from = map->GetPlot(before);
    const auto* to = map->GetPlot(after);
    if (from && to && from->GetOwner() != to->GetOwner() &&
        Globals::GetPlayer(pUnit->GetOwner()).GetDiplomacy().IsAtWarWith(to->GetOwner()) &&
        map->GetPlotDistance(before, after) >= 2) {
        UnlockAchievement(pUnit->GetOwner(), "VSV_ACHIEVEMENT_16");
    }
}

} // namespace GameCore::Context
