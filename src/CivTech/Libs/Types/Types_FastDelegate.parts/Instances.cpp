#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "au/fastdelegate/Instances.cpp.h"

class FAutoVariableBase;
namespace Data { class TypedVariantMap; }
namespace GameCore::Events { class EventData1; }
namespace GameCore::Pathfinder { class Instance; class WorkingNode; }
namespace GameCore::Formation { class Movement; }
namespace GameCore::Map::Area { class Builder; }
namespace GameCore::Map::Region { class Builder; }
namespace GameCore::Map::Territory { class Builder; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Trade { class Movement; }

namespace fastdelegate {

using GameCore::Events::CacheEventData;
using GameCore::Events::EventData1;
using GameCore::Pathfinder::WorkingNode;
using Finder = GameCore::Pathfinder::Instance;
using Player = GameCore::Player::Instance;
using Cost = FixedPointT<8u>;

template void FastDelegate1<const CacheEventData&, void>::operator=(const FastDelegate1&);
template bool FastDelegate1<const CacheEventData&, void>::empty() const;
template FastDelegate1<FAutoVariableBase*, void>::FastDelegate1(const FastDelegate1&);
template void FastDelegate1<FAutoVariableBase*, void>::bind(void (*)(FAutoVariableBase*));
template void FastDelegate1<FAutoVariableBase*, void>::InvokeStaticFunction(FAutoVariableBase*) const;
template int FastDelegate1<const Player*, int>::operator()(const Player*) const;

template void FastDelegate2<const void*, Finder*, void>::operator=(const FastDelegate2&);
template bool FastDelegate2<const void*, Finder*, void>::empty() const;
template void FastDelegate2<WorkingNode*, Finder*, int>::operator=(int (*)(WorkingNode*, Finder*));
template void FastDelegate2<unsigned short, const char*, unsigned short>::bind(unsigned short (*)(unsigned short, const char*));
template unsigned short FastDelegate2<unsigned short, const char*, unsigned short>::InvokeStaticFunction(unsigned short, const char*) const;

using EventDelegate = FastDelegate3<unsigned int, const EventData1*, const Data::TypedVariantMap*, void>;
template void EventDelegate::operator=(const EventDelegate&);
template void EventDelegate::bind(void (*)(unsigned int, const EventData1*, const Data::TypedVariantMap*));
template void EventDelegate::operator()(unsigned int, const EventData1*, const Data::TypedVariantMap*) const;
template bool EventDelegate::empty() const;
template void EventDelegate::InvokeStaticFunction(unsigned int, const EventData1*, const Data::TypedVariantMap*) const;

using HeuristicDelegate = FastDelegate4<int, int, const void*, Finder*, int>;
template HeuristicDelegate::FastDelegate4(
    GameCore::Formation::Movement*, int (GameCore::Formation::Movement::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2cec440
template HeuristicDelegate::FastDelegate4(GameCore::Map::Area::Builder*, int (GameCore::Map::Area::Builder::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2d09420
template HeuristicDelegate::FastDelegate4(GameCore::Map::Region::Builder*, int (GameCore::Map::Region::Builder::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2d1df10
template HeuristicDelegate::FastDelegate4(GameCore::Map::Territory::Builder*, int (GameCore::Map::Territory::Builder::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2c11070
template HeuristicDelegate::FastDelegate4(GameCore::Trade::Movement*, int (GameCore::Trade::Movement::*)(int, int, const void*, Finder*));
template void HeuristicDelegate::operator=(const HeuristicDelegate&);
template void HeuristicDelegate::operator=(int (*)(int, int, const void*, Finder*));
template void HeuristicDelegate::bind(int (*)(int, int, const void*, Finder*));
template int HeuristicDelegate::operator()(int, int, const void*, Finder*) const;
// (conversion instantiation removed)
template bool HeuristicDelegate::operator!=(int (*)(int, int, const void*, Finder*));
template bool HeuristicDelegate::empty() const;
template int HeuristicDelegate::InvokeStaticFunction(int, int, const void*, Finder*) const;

template void FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Finder*, Cost>::operator=(const FastDelegate5&);
using RangeDelegate = FastDelegate5<int, int, int, int, Cost, int>;
template void RangeDelegate::operator=(int (*)(int, int, int, int, Cost));
template void RangeDelegate::bind(int (*)(int, int, int, int, Cost));
template int RangeDelegate::operator()(int, int, int, int, Cost) const;
template bool RangeDelegate::operator==(int (*)(int, int, int, int, Cost));
template int RangeDelegate::InvokeStaticFunction(int, int, int, int, Cost) const;
template bool FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Finder*, int>::empty() const;

} // namespace fastdelegate
