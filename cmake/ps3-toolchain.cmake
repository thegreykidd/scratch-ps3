set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR powerpc64)

if(NOT DEFINED ENV{PS3DEV})
    message(FATAL_ERROR "PS3DEV is not set")
endif()

set(PS3DEV "$ENV{PS3DEV}")
set(PS3 TRUE)

set(PS3_PPU_BIN "${PS3DEV}/ppu/bin")
if(NOT EXISTS "${PS3_PPU_BIN}/ppu-gcc")
    set(PS3_PPU_BIN "${PS3DEV}/bin")
endif()

set(CMAKE_C_COMPILER "${PS3_PPU_BIN}/ppu-gcc")
set(CMAKE_CXX_COMPILER "${PS3_PPU_BIN}/ppu-g++")
set(CMAKE_AR "${PS3_PPU_BIN}/ppu-ar")
set(CMAKE_RANLIB "${PS3_PPU_BIN}/ppu-ranlib")
set(CMAKE_STRIP "${PS3_PPU_BIN}/ppu-strip")

set(CMAKE_C_FLAGS_INIT "-I${PS3DEV}/ppu/include -I${PS3DEV}/portlibs/ppu/include -I${PS3DEV}/portlibs/ppu/include/SDL -I${PS3DEV}/portlibs/ppu/include/SDL2 -D_GLIBCXX_USE_C99=1")
set(CMAKE_CXX_FLAGS_INIT "-I${PS3DEV}/ppu/include -I${PS3DEV}/portlibs/ppu/include -I${PS3DEV}/portlibs/ppu/include/SDL -I${PS3DEV}/portlibs/ppu/include/SDL2 -D_GLIBCXX_USE_C99=1")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-L${PS3DEV}/ppu/lib -L${PS3DEV}/portlibs/ppu/lib")

set(CMAKE_C_FLAGS_INIT "${CMAKE_C_FLAGS_INIT} -mcpu=cell")
set(CMAKE_CXX_FLAGS_INIT "${CMAKE_CXX_FLAGS_INIT} -mcpu=cell")

set(CMAKE_FIND_ROOT_PATH
    "${PS3DEV}"
    "${PS3DEV}/ppu"
    "${PS3DEV}/portlibs/ppu"
)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
