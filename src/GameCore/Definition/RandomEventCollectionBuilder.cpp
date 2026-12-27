#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RandomEventCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "au/GameCore/Definition/RandomEventCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208840
GameCore::Definition::RandomEvent * RandomEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245100
    auto* row = new RandomEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAvoidTerritory(query->GetBool(1));
    row->SetChanceIncreasePerDegree(query->GetInt(2));
    row->SetClimateChangePoints(query->GetInt(3));
    row->SetDescription(query->GetText(4));
    row->SetDuration(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffectOperatorType(nullptr);
    } else {
        row->SetEffectOperatorType(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffectString(nullptr);
    } else {
        row->SetEffectString(query->GetText(7));
    }
    row->SetFertilityRemovalChance(query->GetInt(8));
    row->SetIsGlobal(query->GetBool(9));
    row->SetIsHaltsFloodFertility(query->GetBool(10));
    row->SetIsHaltsStormFertility(query->GetBool(11));
    row->SetHexes(query->GetInt(12));
    row->SetIceLoss(query->GetInt(13));
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconLarge(nullptr);
    } else {
        row->SetIconLarge(query->GetText(14));
    }
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconSmall(nullptr);
    } else {
        row->SetIconSmall(query->GetText(15));
    }
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLongDescription(nullptr);
    } else {
        row->SetLongDescription(query->GetText(16));
    }
    row->SetMinTurnAtRisk(query->GetInt(17));
    row->SetMitigatedYieldReduction(query->GetInt(18));
    row->SetMovement(query->GetInt(19));
    row->SetName(query->GetText(20));
    if (query->ColumnType(21) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNaturalWonder(nullptr);
    } else {
        row->SetNaturalWonder(query->GetText(21));
    }
    row->SetRandomEventType(query->GetText(22));
    row->SetSeverity(query->GetInt(23));
    row->SetSpacing(query->GetInt(24));
    row->SetIsTargetCities(query->GetBool(25));
    row->SetIsUnitTriggered(query->GetBool(26));
    return row;
}





} // namespace GameCore::Definition
