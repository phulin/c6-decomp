#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/InsertMode.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Types/BufferVector.inl"
#include "Types/Vector.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371ca0
const char * UnitTeleport::GetTypeName() { return "EFFECT_UNIT_TELEPORT"; }

// Linux XP2 RVA 0x2371cb0
void UnitTeleport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2371cc0
bool UnitTeleport::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinRange = args.GetNumericValue("MinRange", 0).AsInt();
    m_iMaxRange = args.GetNumericValue("MaxRange", 9999).AsInt();
    if (m_iMinRange < 0) m_iMinRange = 0;
    if (m_iMaxRange < 0) m_iMaxRange = 0;
    if (m_iMaxRange < m_iMinRange) m_iMaxRange = m_iMinRange;
    return true;
}

// Linux XP2 RVA 0x2371dc0
bool UnitTeleport::Apply(GameEffects::UnitReference object) {
    if (!GameCore::Unit::Operations::TeleportTo::CanUnitEverTeleport(object)) return false;

    if (GameCore::ObjectPairing::Manager::GetInstance().GetParent(object->GetComponentID()).IsValid()) {
        return true;
    }

    const auto * formation = object->GetFormation();
    if (formation && formation->GetUnitCount() >= 2 && formation->GetUnitID(0) != object->GetID()) {
        return true;
    }

    auto & operations = GameCore::Unit::Operations::Manager::Edit();
    GameCore::PlotCoord location = object->GetLocation();
    const GameCore::Map::IInstance & map = GameCore::Map::Get();
    if (!location.IsValid()) return false;

    const int oppositeX = (location.x + map.GetGridWidth() / 2) % map.GetGridWidth();
    const int oppositeY = (location.y + map.GetGridHeight() / 2) % map.GetGridHeight();
    const auto * opposite = map.GetPlot(oppositeX, oppositeY);
    if (!opposite) return false;

    auto * storage = static_cast<unsigned short *>(__builtin_alloca(74));
    Types::BufferVector<unsigned short> destinations(storage, 74);
    const int halfWidth = map.GetGridWidth() / 2;
    const int halfHeight = map.GetGridHeight() / 2;
    const int halfMaxDimension = halfWidth > halfHeight
        ? map.GetGridWidth() / 2 : map.GetGridHeight() / 2;
    const int maxRadius = std::min(m_iMaxRange, halfMaxDimension);
    int radius = std::min(m_iMinRange, maxRadius) - 1;
    for (;;) {
        ++radius;
        map.IterateRing(opposite, static_cast<unsigned int>(radius),
            // Linux XP2 RVA 0x23fcec0
            [&destinations, object](const GameCore::Map::Plot::Instance * plot) {
                const unsigned int size = destinations.size();
                if (!plot) return;
                if (size > 36) return;
                if (!GameCore::Unit::Operations::TeleportTo::IsValidTeleportDestination(object, plot)) return;
                destinations.push_back(static_cast<unsigned short>(plot->GetIndex()));
            });
        if (destinations.size() <= 36) {
            if (radius < maxRadius) continue;
        }
        break;
    }

    if (destinations.size()) {
        const auto index = GameCore::Game::GetInstance().GetRandNum(
            static_cast<GameCore::IntRange>(destinations.size()), "Unit Teleport to other side of world roll");
        const GameCore::PlotCoord destination = map.GetPlotXY(destinations[index]);
        if (destination.IsValid()) {
            GameCore::Unit::Operations::Request request;
            GameCore::Unit::Operations::TeleportTo::MakeRequest(destination, &request);
            operations.Add(object, request, GameCore::Unit::Operations::APPEND);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23720f0
bool UnitTeleport::Remove(GameEffects::UnitReference object) { return true; }

} // namespace GameEffects::Effects
