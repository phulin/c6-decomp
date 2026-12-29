#pragma once

// These names are passed to the allocator as part of the allocation record.
// XP2 records the build machine's spelling and case, including for headers.
namespace Platform::AllocationSites {
#ifdef _WIN32
constexpr const char* GameEffectsMemory = R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\core\common\gameeffects\GameEffects_Memory.h)";
constexpr const char* PlatformAllocators = R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\Platform\Common\Platform_Allocators.h)";
constexpr const char* AutoVariable = R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\AutoVariable\FAutoVariable.h)";
constexpr const char* RecycledIDContainer = R"(G:\BuildAgent\work\26d31e7d2eca7bbe\Civ6\Src\GameCore\Interfaces\RecycledIDContainer.h)";
constexpr const char* QuestsManager = R"(g:\buildagent\work\26d31e7d2eca7bbe\civ6\src\gamecore\shared\base\Quests_Manager.h)";
#else
constexpr const char* GameEffectsMemory = "../../../Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h";
constexpr const char* PlatformAllocators = "../../../CivTech/Libs/Platform/Common/Platform_Allocators.h";
constexpr const char* AutoVariable = "../../../CivTech/Libs/AutoVariable/FAutoVariable.h";
constexpr const char* RecycledIDContainer = "../../../Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h";
constexpr const char* QuestsManager = "../../../Civ6/Src/GameCore/Shared/Base/Quests_Manager.h";
#endif
} // namespace Platform::AllocationSites
