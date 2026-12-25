"""Fetch Intel TBB 4.3, add the arena calls Civ6 expects and build it.

Civ6 ships a TBB that reports interface 8005 and exports one function the
public releases lack, task_arena_base::internal_spawn. This uses the nearest
public release, 4.3 update 6 (interface 8006), and adds that function. TBB is
GPLv2 with the runtime exception, so nothing from it is kept in the repository.
"""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import os
from pathlib import Path
import subprocess
import tarfile
import urllib.request

ROOT = Path(__file__).resolve().parents[1]
CACHE = ROOT / "target/reconstruction"
TREE = CACHE / "TBB-4.3u6"
INCLUDE = TREE / "include"
LIBRARY = TREE / "libtbb.a"
URL = "https://snapshot.debian.org/file/9b547249b4ef8c58e574c927d895232634cc7d3e"
SHA256 = "1de251c3743345889c246b4b081a2f8dd27dbed01b567f5ce42fb2231983a75b"
# Civ6's library turned task priorities off. This release does not compile that way.
DEFINES = ("-D__TBB_BUILD=1", "-DUSE_PTHREAD", "-D__TBB_DYNAMIC_LOAD_ENABLED=0", "-D__TBB_SOURCE_DIRECTLY_INCLUDED=1")
SKIPPED = {"itt_notify.cpp"}

EDITS = {
    "include/tbb/task_arena.h": [
        ("    void __TBB_EXPORTED_METHOD internal_wait() const;\n",
         "    void __TBB_EXPORTED_METHOD internal_wait() const;\n"
         "    void __TBB_EXPORTED_METHOD internal_spawn( task&, task*& ) const;\n"),
        ("    //! Returns true if the arena is active (initialized); false otherwise.\n",
         "    // Civ6 VA 0x3c3fcc8, 0x3c3fecc and 0x3c3ff44\n"
         "    void wait_until_empty() { initialize(); internal_wait(); }\n"
         "    void spawn( task& t ) { initialize(); internal_spawn( t, t.prefix().next ); }\n"
         "    void spawn( task_list& list ) {\n"
         "        if( task* t = list.first ) {\n"
         "            initialize();\n"
         "            internal_spawn( *t, *list.next_ptr );\n"
         "            list.clear();\n"
         "        }\n"
         "    }\n"
         "    task_group_context& context() { initialize(); return *my_context; }\n\n"
         "    //! Returns true if the arena is active (initialized); false otherwise.\n"),
    ],
    "include/tbb/task.h": [
        ("        friend class tbb::task_list;\n", "        friend class tbb::task_list;\n        friend class tbb::interface7::task_arena;\n"),
        ("    friend class task_list;\n    friend class internal::scheduler;\n",
         "    friend class task_list;\n    friend class interface7::task_arena;\n    friend class internal::scheduler;\n"),
        ("    friend class task;\n    friend class interface5::internal::task_base;\npublic:\n    //! Construct empty list\n",
         "    friend class task;\n    friend class interface7::task_arena;\n    friend class interface5::internal::task_base;\npublic:\n    //! Construct empty list\n"),
        ("class task_list;\nclass task_group_context;\n", "class task_list;\nclass task_group_context;\nnamespace interface7 { class task_arena; }\n"),
    ],
    "src/tbb/arena.cpp": [
        ("/*static*/ int task_arena_base::internal_current_slot() {\n", """\
// Behaves like the function of this name in Civ6's libtbb.so.2 at 0x1e760. The
// caller borrows the arena's master slot when it is free. Otherwise the tasks
// join the arena's queue, and one of its threads picks them up.
void task_arena_base::internal_spawn( task& first, task*& next ) const {
    generic_scheduler* s = governor::local_scheduler_if_initialized();
    if( !__TBB_load_with_acquire(my_arena->my_slots[0].my_scheduler)
        && as_atomic(my_arena->my_slots[0].my_scheduler).compare_and_swap(s, NULL) == NULL ) {
        nested_arena_context scope(s, my_arena, !my_master_slots, true);
        s->local_spawn( first, next );
        return;
    }
    for( task* t = &first; ; ) {
        // An enqueued task may run and be freed at once.
        const bool last = &t->prefix().next == &next;
        task* following = t->prefix().next;
        my_arena->enqueue_task( *t, 0, s->my_random );
        if( last ) break;
        t = following;
    }
}

/*static*/ int task_arena_base::internal_current_slot() {
"""),
    ],
}


def fetch():
    """Unpack and patch the sources once. The stamp covers the edits too."""
    stamp = TREE / "stamp"
    key = hashlib.sha256((SHA256 + repr((EDITS, DEFINES, "rml_tbb"))).encode()).hexdigest()
    if stamp.exists() and stamp.read_text() == key:
        return INCLUDE
    archive = CACHE / "tbb-4.3u6.tar.xz"
    if not archive.exists():
        CACHE.mkdir(parents=True, exist_ok=True)
        with urllib.request.urlopen(URL, timeout=250) as stream:
            data = stream.read()
        if hashlib.sha256(data).hexdigest() != SHA256:
            raise SystemExit("The TBB archive does not have the expected hash")
        archive.write_bytes(data)
    if hashlib.sha256(archive.read_bytes()).hexdigest() != SHA256:
        raise SystemExit(f"{archive} does not have the expected hash")
    with tarfile.open(archive) as tar:
        for member in tar.getmembers():
            path = Path(*Path(member.name).parts[1:])
            if member.isfile() and path.parts and path.parts[0] in ("include", "src", "COPYING") and ".." not in path.parts:
                output = TREE / path
                output.parent.mkdir(parents=True, exist_ok=True)
                output.write_bytes(tar.extractfile(member).read())
    for name, edits in EDITS.items():
        text = (TREE / name).read_text()
        for old, new in edits:
            if text.count(old) != 1:
                raise SystemExit(f"Unexpected TBB {name}: {old.strip()[:60]}")
            text = text.replace(old, new)
        (TREE / name).write_text(text)
    # The upstream makefiles generate this with build host details.
    (INCLUDE / "version_string.ver").write_text('#define __TBB_VERSION_STRINGS(N) ""\n')
    LIBRARY.unlink(missing_ok=True)
    stamp.write_text(key)
    return INCLUDE


def build(compiler, jobs=8):
    fetch()
    if LIBRARY.exists():
        return LIBRARY
    sources = [p for p in sorted((TREE / "src/tbb").glob("*.cpp")) if p.name not in SKIPPED]
    sources.append(TREE / "src/rml/client/rml_tbb.cpp")
    objects = TREE / "objects"
    objects.mkdir(exist_ok=True)

    def one(source):
        output = objects / (source.stem + ".o")
        done = subprocess.run([compiler, *DEFINES, "-I", str(INCLUDE), "-I", str(TREE / "src"), "-I", str(TREE / "src/rml/include"),
                               "-O2", "-g0", "-fPIC", "-w", "-x", "c++", "-c", str(source), "-o", str(output)], text=True, capture_output=True)
        return output, done.stderr if done.returncode else ""

    with ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(one, sources))
    if errors := [error for _, error in results if error]:
        raise SystemExit("\n".join(errors)[:6000])
    partial = LIBRARY.with_suffix(".tmp")
    partial.unlink(missing_ok=True)
    subprocess.run(["ar", "rcs", str(partial), *(str(o) for o, _ in results)], check=True)
    os.replace(partial, LIBRARY)
    return LIBRARY


if __name__ == "__main__":
    print(build(str(ROOT / "tools/reconstruction/clang6.sh")))
