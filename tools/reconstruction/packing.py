"""Recover XP2 layout details lost by the merged declaration index."""


def recover_layouts(records, aliases):
    for record in records:
        name = record["name"]
        if name == "Platform::ReadWriteLock":
            # Platform_Atomics.h:27 has just one int32 at zero, size 64.
            # TempHeap's next field is at 64 and its final size is 128.
            record["alignment"] = 64
        elif name == "GameCore::Pathfinder::Instance":
            # Instance ends at 976. TwoLayer and Trade::MovementPathFinder
            # both add 8 bytes there and round to 992, implying 16 alignment.
            record["alignment"] = 16
        elif name == "hks::HksClosure::MethodCache":
            # Closure.h:145 embeds the 20-byte pair of pointers and counters
            # at byte 33. Only this nested type is byte packed.
            record["pack"] = 1

    # DWARF member 0x003a7c2e (nCurrSize, byte 18) refers to typedef
    # 0x00411c79 in Pathfinder_NodeVector.h:35. The merged global alias
    # instead came from EASTL/string.h:292, whose size_type is class-local.
    for alias in aliases:
        if alias["name"] == "size_type" and alias["file"].endswith("/EASTL/string.h"):
            capacity = next((a for a in aliases if a["name"] == "capacity_type"
                             and a["file"].endswith("/Pathfinder_NodeVector.h")), None)
            if capacity:
                alias.update(file=capacity["file"], line=35, type="unsigned short",
                             decl="using size_type = unsigned short;")
