// file-local operators declared elsewhere: leave them as external calls
#define C6_LENIENT
#include "GameEffects/Memory/Allocator.inl"
#include "c6ops.hpp"
#include "c6prog.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "c6elems.hpp"
#include "Serialization/GameContainers.inl"
namespace Data { class TypedVariantMap; class VariantMap; Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&); Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&); }
namespace Serialization { class IStream; class OStream; OStream& operator<<(OStream&, const GameCore::AI::Control::ControlPriority&); IStream& operator>>(IStream&, GameCore::AI::Control::ControlPriority&); }
#include "FAutoVariable.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/GrandStrategicScoring.cpp.h"
#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_GPP_GENERAL;
extern PseudoYieldTypes PSEUDOYIELD_GPP_MUSICIAN;
extern PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT;
extern PseudoYieldTypes PSEUDOYIELD_DISTRICT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2123770
GameCore::FixedPoint GrandStrategic::GetSettleScoreFor(const GameCore::PlotCoord& location) const {
    FixedPointT<8> plotScore(-1);
    for (const auto& settleRegions : m_settleCities.get()) {
        for (const auto& plotEval : settleRegions) {
            if (plotEval.Location == location) return plotEval.Score;
        }
    }
    return plotScore;
}

// Linux XP2 RVA 0x2122b50
int GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord& location,
                                          GameCore::PlotCoord excludeLocation) const {
    FixedPointT<8> bestScore(0);
    for (const auto& settleCity : m_settleCities.get()) {
        if (settleCity.HasLocation() && settleCity.begin()->Score > bestScore &&
            excludeLocation != settleCity.begin()->Location) {
            bestScore = settleCity.begin()->Score;
            location = settleCity.begin()->Location;
        }
    }
    return bestScore.AsInt();
}

// Linux XP2 RVA 0x2123a00
GameCore::FixedPoint GrandStrategic::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost[static_cast<std::int64_t>(yield)] +
           m_victoryManager.get().YieldBonus(yield) +
           m_yieldSensitivityBoost.get()[static_cast<int>(yield)] +
           m_pPlayer->GetEconomicAI().YieldBonus(yield) +
           m_pPlayer->GetReligiousAI().YieldBonus(yield);
}

// Linux XP2 RVA 0x2123840
GameCore::FixedPoint GrandStrategic::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    const int index = static_cast<int>(yield);
    FixedPointT<8> value = std::max(
        FixedPointT<8>(-1.0f),
        m_pseudoYieldPriorityBoost[index] + m_pseudoYieldAdjustments[index] +
            m_victoryManager.get().PseudoYieldBonus(yield) + m_pPlayer->GetMilitaryAI().PseudoYieldBonus(yield));

    if (yield >= PSEUDOYIELD_GPP_GENERAL && yield <= PSEUDOYIELD_GPP_MUSICIAN) {
        const int points = GameCore::Game::Eras::Get().GetPlayerEraScorePerGreatPersonEarned(m_pPlayer->GetID());
        value += ValueManager::NormalizePseudoYields(
            FixedPointT<8>(points), PSEUDOYIELD_GOLDENAGE_POINT, m_pPlayer, static_cast<GameCore::PlayerTypes>(-1));
    }
    if (yield == PSEUDOYIELD_DISTRICT) {
        const auto* era = Definitions::GetEraDefinitions().At(
            static_cast<uint32_t>(m_pPlayer->GetEra()));
        value += FixedPointT<8>(era->GetChronologyIndex() * 0.5f);
    }
    return value;
}

} // namespace GameCore::AI
