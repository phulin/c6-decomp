#if AU < 3
#include "GameCore/City/CityIdentityPressure.hpp"
#include "GameCore/City/GovernorIdentityPressure.hpp"
#include "GameCore/City/GreatWorkIdentityPressure.hpp"
#include "GameCore/City/WonderIdentityPressure.hpp"
#endif
#if AU < 2
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/City/CulturalIdentity.inl"
#include "auto/GameCore/Player/CityID.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Lua/ICityCulturalIdentity.inl"
#endif
