#pragma once

// The allocator and logger retain the original build path. Preserve the
// spelling of each directory and concatenate at compile time.
#ifdef _WIN32
#define C6_SRC_ROOT R"(G:\BuildAgent\work\26d31e7d2eca7bbe\)"
#define C6_SRC_CORE_CACHE(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Cache\)" file
#define C6_SRC_CORE_COMMON(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Common\)" file
#define C6_SRC_CORE_COMMON_CITY_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Common\CityCommands\)" file
#define C6_SRC_CORE_COMMON_CITY_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Common\CityOperations\)" file
#define C6_SRC_CORE_COMMON_MAP_GEN(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Common\MapGen\)" file
#define C6_SRC_CORE_COMMON_MESSAGES(file) R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\messages\)" file
#define C6_SRC_CORE_COMMON_NOTIFICATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Common\Notifications\)" file
#define C6_SRC_CORE_COMMON_UNIT_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Core\Common\UnitOperations\)" file
#define C6_SRC_DATA_VARIANT(file) C6_SRC_ROOT R"(CivTech\Libs\DataVariant\)" file
#define C6_SRC_SHARED(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\)" file
#define C6_SRC_SHARED_BASE(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\)" file
#define C6_SRC_SHARED_BASE_CACHE(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\Cache\)" file
#define C6_SRC_SHARED_BASE_CITY_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\CityCommands\)" file
#define C6_SRC_SHARED_BASE_CITY_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\CityOperations\)" file
#define C6_SRC_SHARED_BASE_LUA(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\Lua\)" file
#define C6_SRC_SHARED_BASE_NOTIFICATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\Notifications\)" file
#define C6_SRC_SHARED_BASE_UNIT_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\UnitCommands\)" file
#define C6_SRC_SHARED_BASE_UNIT_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\Base\UnitOperations\)" file
#define C6_SRC_SHARED_XP1(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP1\)" file
#define C6_SRC_SHARED_XP1_CACHE(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP1\Cache\)" file
#define C6_SRC_SHARED_XP1_CITY_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP1\CityCommands\)" file
#define C6_SRC_SHARED_XP1_LUA(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP1\Lua\)" file
#define C6_SRC_SHARED_XP1_UNIT_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP1\UnitCommands\)" file
#define C6_SRC_SHARED_XP1_UNIT_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP1\UnitOperations\)" file
#define C6_SRC_SHARED_XP2(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\)" file
#define C6_SRC_SHARED_XP2_CACHE(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\Cache\)" file
#define C6_SRC_SHARED_XP2_CITY_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\CItyCommands\)" file
#define C6_SRC_SHARED_XP2_CITY_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\CityOperations\)" file
#define C6_SRC_SHARED_XP2_LUA(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\Lua\)" file
#define C6_SRC_SHARED_XP2_UNIT_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\UnitCommands\)" file
#define C6_SRC_SHARED_XP2_UNIT_OPERATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\Shared\XP2\UnitOperations\)" file
#define C6_SRC_TYPES(file) C6_SRC_ROOT R"(CivTech\Libs\Types\)" file
#define C6_SRC_XP2_CACHE(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\XP2\Cache\)" file
#define C6_SRC_XP2_COMMON(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\XP2\Common\)" file
#define C6_SRC_XP2_COMMON_DIPLOMACY_DEALS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\XP2\Common\DiplomacyDeals\)" file
#define C6_SRC_XP2_COMMON_NOTIFICATIONS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\XP2\Common\Notifications\)" file
#define C6_SRC_XP2_COMMON_UNIT_COMMANDS(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\XP2\Common\UnitCommands\)" file
#define C6_SRC_XP2_TARGET(file) C6_SRC_ROOT R"(Civ6\Src\GameCore\XP2\Target\)" file
#else
#define C6_SRC_ROOT "../../Public/Mac/../../../Civ6/Src/GameCore/"
#define C6_SRC_CORE_CACHE(file) C6_SRC_ROOT "Core/Cache/" file
#define C6_SRC_CORE_COMMON(file) C6_SRC_ROOT "Core/Common/" file
#define C6_SRC_CORE_COMMON_CITY_COMMANDS(file) C6_SRC_ROOT "Core/Common/CityCommands/" file
#define C6_SRC_CORE_COMMON_CITY_OPERATIONS(file) C6_SRC_ROOT "Core/Common/CityOperations/" file
#define C6_SRC_CORE_COMMON_MAP_GEN(file) C6_SRC_ROOT "Core/Common/MapGen/" file
#define C6_SRC_CORE_COMMON_MESSAGES(file) C6_SRC_ROOT "Core/Common/Messages/" file
#define C6_SRC_CORE_COMMON_NOTIFICATIONS(file) C6_SRC_ROOT "Core/Common/Notifications/" file
#define C6_SRC_CORE_COMMON_UNIT_OPERATIONS(file) C6_SRC_ROOT "Core/Common/UnitOperations/" file
#define C6_SRC_DATA_VARIANT(file) "../../../CivTech/Libs/DataVariant/" file
#define C6_SRC_SHARED(file) "../../../Civ6/Src/GameCore/Shared/" file
#define C6_SRC_SHARED_BASE(file) C6_SRC_ROOT "Shared/Base/" file
#define C6_SRC_SHARED_BASE_CACHE(file) C6_SRC_ROOT "Shared/Base/Cache/" file
#define C6_SRC_SHARED_BASE_CITY_COMMANDS(file) C6_SRC_ROOT "Shared/Base/CityCommands/" file
#define C6_SRC_SHARED_BASE_CITY_OPERATIONS(file) C6_SRC_ROOT "Shared/Base/CityOperations/" file
#define C6_SRC_SHARED_BASE_LUA(file) C6_SRC_ROOT "Shared/Base/Lua/" file
#define C6_SRC_SHARED_BASE_NOTIFICATIONS(file) C6_SRC_ROOT "Shared/Base/Notifications/" file
#define C6_SRC_SHARED_BASE_UNIT_COMMANDS(file) C6_SRC_ROOT "Shared/Base/UnitCommands/" file
#define C6_SRC_SHARED_BASE_UNIT_OPERATIONS(file) C6_SRC_ROOT "Shared/Base/UnitOperations/" file
#define C6_SRC_SHARED_XP1(file) C6_SRC_ROOT "Shared/XP1/" file
#define C6_SRC_SHARED_XP1_CACHE(file) C6_SRC_ROOT "Shared/XP1/Cache/" file
#define C6_SRC_SHARED_XP1_CITY_COMMANDS(file) C6_SRC_ROOT "Shared/XP1/CityCommands/" file
#define C6_SRC_SHARED_XP1_LUA(file) C6_SRC_ROOT "Shared/XP1/Lua/" file
#define C6_SRC_SHARED_XP1_UNIT_COMMANDS(file) C6_SRC_ROOT "Shared/XP1/UnitCommands/" file
#define C6_SRC_SHARED_XP1_UNIT_OPERATIONS(file) C6_SRC_ROOT "Shared/XP1/UnitOperations/" file
#define C6_SRC_SHARED_XP2(file) C6_SRC_ROOT "Shared/XP2/" file
#define C6_SRC_SHARED_XP2_CACHE(file) C6_SRC_ROOT "Shared/XP2/Cache/" file
#define C6_SRC_SHARED_XP2_CITY_COMMANDS(file) C6_SRC_ROOT "Shared/XP2/CItyCommands/" file
#define C6_SRC_SHARED_XP2_CITY_OPERATIONS(file) C6_SRC_ROOT "Shared/XP2/CityOperations/" file
#define C6_SRC_SHARED_XP2_LUA(file) C6_SRC_ROOT "Shared/XP2/Lua/" file
#define C6_SRC_SHARED_XP2_UNIT_COMMANDS(file) C6_SRC_ROOT "Shared/XP2/UnitCommands/" file
#define C6_SRC_SHARED_XP2_UNIT_OPERATIONS(file) C6_SRC_ROOT "Shared/XP2/UnitOperations/" file
#define C6_SRC_TYPES(file) "../../../CivTech/Libs/Types/" file
#define C6_SRC_XP2_CACHE(file) C6_SRC_ROOT "XP2/Cache/" file
#define C6_SRC_XP2_COMMON(file) C6_SRC_ROOT "XP2/Common/" file
#define C6_SRC_XP2_COMMON_DIPLOMACY_DEALS(file) C6_SRC_ROOT "XP2/Common/DiplomacyDeals/" file
#define C6_SRC_XP2_COMMON_NOTIFICATIONS(file) C6_SRC_ROOT "XP2/Common/Notifications/" file
#define C6_SRC_XP2_COMMON_UNIT_COMMANDS(file) C6_SRC_ROOT "XP2/Common/UnitCommands/" file
#define C6_SRC_XP2_TARGET(file) C6_SRC_ROOT "XP2/Target/" file
#endif
