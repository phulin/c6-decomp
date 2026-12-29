#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Definition { class Yield; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit { class RockBand; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::RockBand &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::RockBand &);
}

namespace GameCore::Unit {

class RockBand {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::RockBand &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::RockBand &);
    using YieldArray = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>;
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    bool m_bMaxLevel;
    bool m_bMaxPromotions;
    int m_iLevel;
    int m_iAlbumSales;
    int m_iPostTourismBombForeignLoyalty;
    int m_iModifiedRockbandLevelNationalPark;
    int m_iModifiedTourismBombValueNationalPark;
    int m_iModifiedRockbandLevelNaturalWonder;
    int m_iModifiedTourismBombValueNaturalWonder;
    int m_iModifiedTourismBombPlayerRange;
    int m_iModifiedTourismBombValueAtRange;
    int m_iModifiedTourismBombConvertCity;
    int m_iModifiedTourismBombValueTargetPeace;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiModifiedRockbandLevelDistrict;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiModifiedRockbandLevelImprovement;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiModifiedTourismBombValueDistrict;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiModifiedTourismBombValueImprovement;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiConcertPlots;
    GameCore::Unit::RockBand::YieldArray m_aModifiedYieldPerTourismBomb;
public:
    // XP2 declaration 0x2c44fe0
    RockBand();
    // XP2 declaration 0x2c451f0
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c450d0
    void Reset();
    // XP2 declaration 0x2c45230
    int GetAlbumSales() const;
    // XP2 declaration 0x2bf3c80
    void ChangeAlbumSales(int iChange);
    void SetAlbumSales(int);
    // XP2 declaration 0x2808190
    int GetLevel() const;
    // XP2 declaration 0x2bf3cc0
    void ChangeLevel(int iChange);
    // XP2 declaration 0x2bf3d80
    int GetModifiedRockbandLevelDistrict(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x242cb90
    void ChangeModifiedRockbandLevelDistrict(GameCore::DistrictTypes eDistrict, int iAmount);
    // XP2 declaration 0x203f000
    int GetModifiedRockbandLevelImprovement(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x242cbc0
    void ChangeModifiedRockbandLevelImprovement(GameCore::ImprovementTypes eImprovement, int iAmount);
    // XP2 declaration 0x203f030
    int GetModifiedRockbandLevelNationaPark() const;
    // XP2 declaration 0x242cbf0
    void ChangeModifiedRockbandLevelNationalPark(int iAmount);
    // XP2 declaration 0x2bf3ce0
    int GetPostTourismBombForeignLoyalty() const;
    // XP2 declaration 0x242cfc0
    void ChangePostTourismBombForeignLoyalty(int iDelta);
    // XP2 declaration 0x203efd0
    int GetModifiedTourismBombValueDistrict(GameCore::DistrictTypes eDistrict) const;
    // XP2 declaration 0x242cd00
    void ChangeModifiedTourismBombValueDistrict(GameCore::DistrictTypes eDistrict, int iAmount);
    // XP2 declaration 0x2bf3ba0
    int GetModifiedTourismBombValueImprovement(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x242cda0
    void ChangeModifiedTourismBombValueImprovement(GameCore::ImprovementTypes eImprovement, int iAmount);
    // XP2 declaration 0x2bf3bc0
    int GetModifiedTourismBombValueNationalPark() const;
    // XP2 declaration 0x242cd30
    void ChangeModifiedTourismBombValueNationalPark(int iAmount);
    // XP2 declaration 0x203f040
    int GetModifiedRockbandLevelNaturalWonder() const;
    // XP2 declaration 0x242cc10
    void ChangeModifiedRockbandLevelNaturalWonder(int iAmount);
    // XP2 declaration 0x2bf3bd0
    int GetModifiedTourismBombValueNaturalWonder() const;
    // XP2 declaration 0x242cd50
    void ChangeModifiedTourismBombValueNaturalWonder(int iAmount);
    // XP2 declaration 0x2bf3cf0
    int GetModifiedTourismBombPlayerRange() const;
    // XP2 declaration 0x242cd70
    void ChangeModifiedTourismBombPlayerRange(int iAmount);
    // XP2 declaration 0x2bf3d00
    int GetModifiedTourismBombValueAtRange() const;
    // XP2 declaration 0x242cd80
    void ChangeModifiedTourismBombValueAtRange(int iAmount);
    // XP2 declaration 0x2bf3d10
    bool IsTourismBombConvertCity() const;
    // XP2 declaration 0x242ccd0
    void AddTourismBombCityConvertCity();
    // XP2 declaration 0x242cce0
    void RemoveTourismBombCityConvertCity();
    // XP2 declaration 0x242d080
    void ChangeModifiedYieldPerTourismBomb(GameCore::YieldTypes eYield, int iDelta);
    // XP2 declaration 0x2bf3d20
    int GetModifiedYieldPerTourismBomb(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2dca8f0
    int GetModifiedTourismBombValueTargetPeace() const;
    // XP2 declaration 0x242cc30
    void ChangeModifiedTourismBombValueTargetPeace(int iAmount);
    // XP2 declaration 0x28081a0
    bool IsMaxLevel() const;
    // XP2 declaration 0x2bf3cd0
    void ChangeMaxLevel(bool bNewValue);
    // XP2 declaration 0x28081b0
    bool IsMaxPromotions() const;
    // XP2 declaration 0x2bf3db0
    void ChangeMaxPromotions(bool bNewValue);
    // XP2 declaration 0x2c45280
    void AddConcertPlot(int iPlotIndex);
    // XP2 declaration 0x2c452a0
    bool GetRockBandPlayedAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2c45310
    void GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const;
    // XP2 declaration 0x2c454e0
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueDistrict(DistrictTypes eDistrict) const {
    return m_aiModifiedTourismBombValueDistrict[static_cast<int>(eDistrict)];
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelImprovement(ImprovementTypes eImprovement) const {
    return m_aiModifiedRockbandLevelImprovement[static_cast<int>(eImprovement)];
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelNationaPark() const {
    return m_iModifiedRockbandLevelNationalPark;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelNaturalWonder() const {
    return m_iModifiedRockbandLevelNaturalWonder;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelDistrict(DistrictTypes eDistrict, int iAmount) {
    m_aiModifiedRockbandLevelDistrict[static_cast<int>(eDistrict)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelImprovement(ImprovementTypes eImprovement, int iAmount) {
    m_aiModifiedRockbandLevelImprovement[static_cast<int>(eImprovement)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelNationalPark(int iAmount) {
    m_iModifiedRockbandLevelNationalPark += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedRockbandLevelNaturalWonder(int iAmount) {
    m_iModifiedRockbandLevelNaturalWonder += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueTargetPeace(int iAmount) {
    m_iModifiedTourismBombValueTargetPeace += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::AddTourismBombCityConvertCity() {
    ++m_iModifiedTourismBombConvertCity;
}
}
namespace GameCore::Unit {
inline void RockBand::RemoveTourismBombCityConvertCity() {
    --m_iModifiedTourismBombConvertCity;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueDistrict(DistrictTypes eDistrict, int iAmount) {
    m_aiModifiedTourismBombValueDistrict[static_cast<int>(eDistrict)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueNationalPark(int iAmount) {
    m_iModifiedTourismBombValueNationalPark += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueNaturalWonder(int iAmount) {
    m_iModifiedTourismBombValueNaturalWonder += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombPlayerRange(int iAmount) {
    m_iModifiedTourismBombPlayerRange += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueAtRange(int iAmount) {
    m_iModifiedTourismBombValueAtRange += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedTourismBombValueImprovement(ImprovementTypes eImprovement, int iAmount) {
    m_aiModifiedTourismBombValueImprovement[static_cast<int>(eImprovement)] += iAmount;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangePostTourismBombForeignLoyalty(int iDelta) {
    m_iPostTourismBombForeignLoyalty += iDelta;
}
}
namespace GameCore::Unit {
inline int RockBand::GetLevel() const {
    return m_iLevel;
}
}
namespace GameCore::Unit {
inline bool RockBand::IsMaxLevel() const {
    return m_bMaxLevel;
}
}
namespace GameCore::Unit {
inline bool RockBand::IsMaxPromotions() const {
    return m_bMaxPromotions;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueImprovement(ImprovementTypes eImprovement) const {
    return m_aiModifiedTourismBombValueImprovement[static_cast<int>(eImprovement)];
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueNationalPark() const {
    return m_iModifiedTourismBombValueNationalPark;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueNaturalWonder() const {
    return m_iModifiedTourismBombValueNaturalWonder;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeAlbumSales(int iChange) {
    m_iAlbumSales += iChange;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeLevel(int iChange) {
    m_iLevel += iChange;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeMaxLevel(bool bNewValue) {
    m_bMaxLevel = bNewValue;
}
}
namespace GameCore::Unit {
inline int RockBand::GetPostTourismBombForeignLoyalty() const {
    return m_iPostTourismBombForeignLoyalty;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombPlayerRange() const {
    return m_iModifiedTourismBombPlayerRange;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueAtRange() const {
    return m_iModifiedTourismBombValueAtRange;
}
}
namespace GameCore::Unit {
inline bool RockBand::IsTourismBombConvertCity() const {
    return m_iModifiedTourismBombConvertCity > 0;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedRockbandLevelDistrict(DistrictTypes eDistrict) const {
    return m_aiModifiedRockbandLevelDistrict[static_cast<int>(eDistrict)];
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeMaxPromotions(bool bNewValue) {
    m_bMaxPromotions = bNewValue;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedTourismBombValueTargetPeace() const {
    return m_iModifiedTourismBombValueTargetPeace;
}
}
namespace GameCore::Unit {
inline void RockBand::ChangeModifiedYieldPerTourismBomb(YieldTypes eYield, int iDelta) {
    m_aModifiedYieldPerTourismBomb.edit()[static_cast<int>(eYield)] += iDelta;
}
}
namespace GameCore::Unit {
inline int RockBand::GetModifiedYieldPerTourismBomb(YieldTypes eYield) const {
    return m_aModifiedYieldPerTourismBomb.get()[static_cast<int>(eYield)];
}
}
