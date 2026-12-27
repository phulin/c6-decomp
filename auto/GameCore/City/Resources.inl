#pragma once
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
inline const GameCore::City::Instance & GameCore::City::Resources::GetCity() const {
    return *m_pCity;
}
namespace GameCore::City {
inline void Resources::ChangeHarvestBonusModifier(int iBonusDelta) {
    m_HarvestBonusModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationModifier(int iBonusDelta) {
    m_iExtraAccumulationModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationForStrategicDiversityModifier(int iBonusDelta) {
    m_iExtraAccumulationForStrategicDiversityModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAmenityModifier(int iBonusDelta) {
    m_iExtraAmenityModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeResourceYieldByCount(GameCore::YieldTypes eYield, int iAmount) {
    m_aResourceYieldByCount[int(eYield)] += iAmount;
}
}
namespace GameCore::City {
inline void Resources::ChangeYieldByNumberOfResources(GameCore::YieldTypes eYield, int iAmount) {
    m_aYieldByNumberOfResources[int(eYield)] += iAmount;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain, int iBonusDelta) {
    m_aiExtraAccumulationTerrainModifier[int(eTerrain)] += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource, int iBonusDelta) {
    m_aiExtraAccumulationSpecificResourceModifier[int(eResource)] += iBonusDelta;
}
}
inline const int GameCore::City::Resources::GetExtraAmenityModifier() const {
    return m_iExtraAmenityModifier;
}
namespace GameCore::City {
inline const int Resources::GetExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain) const {
    return m_aiExtraAccumulationTerrainModifier[static_cast<int>(eTerrain)];
}
}
namespace GameCore::City {
inline const int Resources::GetExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource) const {
    return m_aiExtraAccumulationSpecificResourceModifier[static_cast<int>(eResource)];
}
}
