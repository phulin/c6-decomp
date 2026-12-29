"""Common Clang 6 flags shared by XP2 object builds and tests."""
from workspace import ROOT, WORK, eastl_flags
R = str(WORK)
D = str(ROOT)
B = [f'{D}/tools/reconstruction/clang6.sh', '-I'+R+'/src', '-I'+R,
     '-isystem', f'{D}/target/reconstruction/EASTL-3.05.02/include', *eastl_flags(),
     '-DEASTL_NAME_ENABLED=0', '-DEASTL_SIZE_T_32BIT=1', '-DEASTL_LIST_SIZE_CACHE=0',
     '-DC6_LINUX', '-include', R+'/compiler.h', '-w', '-fPIC', '-ffunction-sections',
     '-fdata-sections', '-fno-color-diagnostics']
