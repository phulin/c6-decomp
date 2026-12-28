#pragma once
#include "GameCore/WorldBuilder/City/Functions.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
namespace GameCore::WorldBuilder::City {
inline bool ApplyDistrictAttribute(Database::IDatabaseQuery1* pQuery, GameCore::District::Instance*) {
    pQuery->GetText(1);
    return true;
}
}
