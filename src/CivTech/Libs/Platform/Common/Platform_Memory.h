#pragma once

#include <cstring>

namespace Platform {

enum eMPoolType { c_eMPoolTypeNone = 0, c_eMPoolTypeContainer = 1, c_eMPoolTypeSBA = 2, c_eMPoolTypePlatform = 3, c_eMPoolTypeAppHost = 4, c_eMPoolTypeString = 5, c_eMPoolTypeXml = 6, c_eMPoolTypeFileIO = 7, c_eMPoolTypeFireGrafix = 8, c_eMPoolTypeTextures = 9, c_eMPoolTypeGranny = 10, c_eMPoolTypeWwise = 11, c_eMPoolTypeAudioBanks = 12, c_eMPoolTypeAudioHandles = 13, c_eMPoolTypeJobManager = 14, c_eMPoolTypeFont = 15, c_eMPoolTypeGFC = 16, c_eMPoolTypeUI = 17, c_eMPoolTypeLua = 18, c_eMPoolTypeGame = 19, c_eMPoolTypePhysics = 20, c_eMPoolTypeForkParticles = 21, c_eMPoolTypeSTL = 22, c_eMPoolTypeTool = 23, c_eMPoolTypeGrannyAsset = 24, c_eMPoolTypeGrannyAssetInstance = 25, c_eMPoolTypeFGXModelTemplate = 26, c_eMPoolTypeFGXModelInstance = 27, c_eMPoolTypeEventSystem = 28, c_eMPoolTypeInstructionCache = 29, c_eMPoolTypeTriggerSystem = 30, c_eMPoolTypeStateMachine = 31, c_eMPoolTypeFloatVarList = 32, c_eMPoolTypeDebugMenu = 33, c_eMPoolTypeCurve = 34, c_eMPoolTypeMath = 35, c_eMNetwork = 36, c_eMPoolTypeFireWire = 37, c_eDebugSafetyNet = 38, c_eMPoolTypeModding = 39, c_eMPoolTypeTerrainLib = 40, c_eMPoolTypeTerrainSynthesisLib = 41, c_eSPH = 42, c_eMaterialSystem = 43, c_eMPoolReflection = 44, c_eMPoolSerialization = 45, c_eMPoolXMLSerialization = 46, c_eMPoolParticleSystem = 47, c_eMPoolMovie = 48, c_eMPoolAssetCooker = 49, c_eMPoolAssetObjects = 50, c_eMPoolGameCore = 51, c_eMPoolBLP = 52, c_eMPoolAssetPreviewer = 53, c_eMPoolDatabase = 54, c_eMPoolLocalization = 55, c_eMPoolGameArtSpecification = 56, c_eMPoolArtLoadingState = 57, c_eMPoolFireFX = 58, c_eMPoolTypeUserStart = 1000, };

} // namespace Platform

#include <cstddef>

// Allocation records preserve __FILE__ and __LINE__ from each shipped source revision.
#ifdef _WIN32
#define C6_BUILD_PATH(win, posix) win
#define C6_SOURCE_LINE(win, posix) win
#else
#define C6_BUILD_PATH(win, posix) posix
#define C6_SOURCE_LINE(win, posix) posix
#endif
#define C6_SOURCE_FILE(win, posix) C6_BUILD_PATH(R"(G:\BuildAgent\work\26d31e7d2eca7bbe\)" win, "../../../" posix)
#define C6_GAME_FILE(win, posix) C6_BUILD_PATH(R"(G:\BuildAgent\work\26d31e7d2eca7bbe\Civ6\Src\GameCore\)" win, "../../Public/Mac/../../../Civ6/Src/GameCore/" posix)

namespace Platform {

int GetMemBlockType();
unsigned int strhash(const char* text, std::size_t length, bool ignoreCase);
unsigned int memhash(const void* data, std::size_t bytes);
void memclear_local(void* dest, std::size_t bytes);
void* memcpy(void* dest, const void* source, std::size_t bytes);
void* memmove(void* dest, const void* source, std::size_t bytes);
void* memset(void* dest, int value, std::size_t bytes);
void* Malloc(std::size_t bytes, const char* file, int line, int pool, int tag);
void Free(void* data);
void* MallocAligned(std::size_t bytes, std::size_t alignment, const char* file,
                    int line, int pool, int tag);
void FreeAligned(void* data) noexcept;

} // namespace Platform

void* operator new[](std::size_t bytes, int block, const char* file, int line, int pool, int tag);
void operator delete[](void* data, int block, const char* file, int line, int pool, int tag) noexcept;

void* operator new(std::size_t bytes, int block, const char* file, int line, int pool, int tag);
void operator delete(void* data, int block, const char* file, int line, int pool, int tag) noexcept;
