"""Compare resolved calculations after XP2 initializes a Standard, Ancient Era game."""

from pathlib import Path
import sys


def rows():
    # kind, a, b, c. All Q8 arguments are raw signed values.
    for turn in range(-5, 1001):
        yield 1, turn, 0, 0
    for year in range(-4010, 2251):
        for month in (-1, 0, 11, 12):
            yield 2, year, month, 0
    for population in range(1, 1001):
        for surplus in range(-8, 7):
            yield 3, population, surplus, surplus
    for cost in (-1, 0, 1, 15, 25, 40, 65, 80, 120, 1000, 10000, 65537):
        for progress in (-256, -1, 0, 1, 255, 256, 257, cost * 128,
                         cost * 256 - 1, cost * 256, cost * 256 + 1):
            for rate in (-256, 0, 1, 2, 255, 256, 257, 767, 768, 1024, 10001):
                yield 4, cost, progress, rate

    # Probe both signs around Standard vote prices, including the point where
    # single-precision rounding can make a one-favor shortfall disappear.
    for n in (*range(1, 101), 1024, 2048, 4096, 20724):
        for delta in (-1, 0, 1):
            for sign in (-1, 1):
                yield 5, sign * n, 5 * n * (n - 1) + delta, 0
    for value in (-2**31, -20725, 0, 20725, 2**31 - 1):
        yield 5, value, value, 0

    # One ballot in input order. Compare every slot after each write or reset.
    for slot in range(-1, 65):
        yield 6, slot, slot + 2, 0
    for reset in (2, 1):  # inactive, then active
        yield 6, 0, 0, reset
        for slot in (63, 0, 64, -1, 32):
            for amount in (2**31 - 1, -2**31, 0, 3):
                yield 6, slot, amount, 0


def prepare(run, research, assets, loader_env):
    # Use the supplied host's real startup and shutdown. Only instrument the
    # test fixture, in a private copy, at its successful pre-PostInitialize read.
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(research / "tools/linux"))
    from localization_gate import prepare as localize
    from rules_launch_fixture import stage, validate

    work = run.directory
    launch = work / "launch"
    stage(assets, launch, preserve_cwd=True)
    run.report["launch"] = validate(assets, launch)
    userdata = work / "userdata"
    userdata.mkdir(mode=0o700)
    _, localization = localize(assets, work / "localization", userdata=userdata)
    root = research / "native/linux"
    original = root / "new_game_fixture.c"
    run.pin(original, "877047db3a4c307ffca27e92c6a2dc0063aaef322c50d2ab59bbb1ce1e503e3c")
    source = original.read_text()
    marker = "snapshot(module,context,out):250;"
    if source.count(marker) != 1:
        raise ValueError("unexpected new game fixture")
    fixture = work / original.name
    fixture.write_text("extern int compare_rules(void *);\n" + source.replace(
        marker, marker + "\n    if (!result) result = compare_rules(module);"))
    files = [root / f"{name}.c" for name in (
        "mod_activation", "host_services", "temp_heap", "filesystem", "localization",
        "network", "new_game_content")]
    files.extend([fixture, Path(__file__).with_suffix(".c").resolve()])
    files.append(Path(__file__).with_name("rules_catalog.c").resolve())
    run.pin(Path(__file__).with_name("rules_catalog.inc").resolve())
    for path in files:
        run.pin(path)
    preload = work / "rules.so"
    run.command("rules-build", ["cc", "-shared", "-fPIC", "-Wall", "-Wextra", "-Werror",
                               "-DC6_MOD_ACTIVATION_PROBE_MAIN", *files, "-ldl", "-o", preload])
    run.pin(preload)
    flags = ("HOST_LUA", "HOST_NETWORK", "LOCALIZATION", "MOD_FILESYSTEM", "MOD_PREPARE_MAIN_THREAD",
             "MOD_CONFIGURE", "MOD_UPDATE_CONSTRUCTOR_CALLBACK", "MOD_CONTENT_PATHS", "MOD_ART_MANAGER",
             "MOD_CLIENT_CONSTRUCTOR", "MOD_UI_CONSTRUCTOR", "MOD_CLEANUP")
    results = work / "rules.expected"
    env = loader_env | localization | {f"C6_{key}": "1" for key in flags} | {
        "LD_PRELOAD": str(preload),
        "C6_HOST_ASSETS": str(assets),
        "C6_HOST_USERDATA": str(userdata),
        "C6_RULES_SOURCE_ROOT": str(launch / "steamassets"),
        "C6_NEW_GAME_SNAPSHOT": str(work / "initial.json"),
        "C6_RULES_RESULTS": str(results),
    }
    return launch / "Civ6", env, results
