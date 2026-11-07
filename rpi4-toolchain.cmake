set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER   arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)

set(ARCH_FLAGS "-mcpu=cortex-a72 -mfpu=neon-fp-armv8 -mfloat-abi=hard")
set(CMAKE_C_FLAGS_INIT   "${ARCH_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "${ARCH_FLAGS}")

# Make find_library() search /usr/lib/arm-linux-gnueabihf
set(CMAKE_LIBRARY_ARCHITECTURE arm-linux-gnueabihf)

# Point pkg-config at the armhf .pc files only
set(ENV{PKG_CONFIG_LIBDIR}
    /usr/lib/arm-linux-gnueabihf/pkgconfig:/usr/share/pkgconfig)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
