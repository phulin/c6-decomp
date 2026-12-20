"""Field aliases and alignment in reconstructed XP2 headers."""
import unittest

from packing import recover_layouts
from render import render


class PackingTest(unittest.TestCase):
    def test_pathfinder_size_type(self):
        size = dict(name="size_type", file="/EASTL/string.h", type="eastl_size_t")
        recover_layouts([], [size, dict(name="capacity_type", file="/Pathfinder_NodeVector.h")])
        self.assertEqual(size["decl"], "using size_type = unsigned short;")
        self.assertEqual((size["file"], size["line"]), ("/Pathfinder_NodeVector.h", 35))

    def test_alignment_and_nesting(self):
        lock = dict(name="Platform::ReadWriteLock", short_name="ReadWriteLock",
                    kind="class", members=[])
        cache = dict(name="hks::HksClosure::MethodCache", short_name="MethodCache",
                     kind="struct", members=[])
        closure = dict(name="hks::HksClosure", short_name="HksClosure", kind="struct",
                       members=[dict(kind="nested", qualified=cache["name"], name="MethodCache"),
                                dict(kind="field", name="m_cache", decl="MethodCache m_cache;")])
        records = {r["name"]: r for r in (lock, cache, closure)}
        recover_layouts(records.values(), [])
        self.assertIn("class alignas(64) ReadWriteLock", render(lock, records, []))
        self.assertEqual(render(closure, records, []), """struct HksClosure {
    struct MethodCache;
    #pragma pack(push, 1)
    struct MethodCache {
    };
    #pragma pack(pop)
    MethodCache m_cache;
};""")
