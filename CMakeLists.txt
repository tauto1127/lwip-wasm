set(LWIP_POSIX_CMAKE_VERSION 3.5.1)
cmake_minimum_required(VERSION ${LWIP_POSIX_CMAKE_VERSION})

# Set WASI-specific flags before project() call
if(CMAKE_TOOLCHAIN_FILE MATCHES "wasi-sdk")
	set(CMAKE_C_COMPILER_WORKS 1)
	set(CMAKE_CXX_COMPILER_WORKS 1)
	set(CMAKE_C_FLAGS_INIT "-Wno-unused-command-line-argument")
	set(CMAKE_CXX_FLAGS_INIT "-Wno-unused-command-line-argument")
endif()

project(lwip-wasm-project
    VERSION 1.0.0
    DESCRIPTION "lwip-posix"
    LANGUAGES C
)

include(default-cmake-options.cmake)

# ASSERTION CHECK 
if (NOT DEFINED LWIP_DIR)
	message(FATAL " LWIP_DIR is not defined")
endif()
if (NOT DEFINED LWIP_CORE_DIR)
	message(FATAL " LWIP_CORE_DIR is not defined")
endif()
if (NOT DEFINED cmsis_DIR)
	message(FATAL " cmsis_DIR is not defined")
endif()

include(${LWIP_DIR}/Filelists.cmake)
if (NOT DEFINED lwip_SRCS)
	message(FATAL " lwip_SRCS is not defined")
endif()
if (NOT DEFINED lwip_core_SRCS)
	message(FATAL " lwip_core_SRCS is not defined")
endif()

message(STATUS "LWIP_DIR " ${LWIP_DIR})
message(STATUS "LWIP_CORE_DIR " ${LWIP_CORE_DIR})

# The WAMR socket extension maps BSD sockets onto WAMR's host imports. A native
# Linux build uses the libc socket calls directly and needs none of it.
set(LWIP_TARGETS lwip)
if(CMAKE_TOOLCHAIN_FILE MATCHES "wasi-sdk")
if(NOT DEFINED WAMR_ROOT)
  set(WAMR_ROOT "${PROJECT_SOURCE_DIR}/../third_party/wamr")
endif()
set(WAMR_SOCKET_CMAKE
    "${WAMR_ROOT}/core/iwasm/libraries/lib-socket/lib_socket_wasi.cmake")
message(STATUS "WAMR_SOCKET_CMAKE " ${WAMR_SOCKET_CMAKE})
if(NOT EXISTS "${WAMR_SOCKET_CMAKE}")
  message(FATAL_ERROR "Failed to locate lib_socket_wasi.cmake. Please set WAMR_ROOT to the WAMR checkout that includes lib-socket.")
endif()

include(${WAMR_SOCKET_CMAKE})

# WAMR may be checked out inside this project. Keep its socket header visible
# while building, but do not export the source-tree path from lwip's install
# package configuration.
set(WAMR_SOCKET_INCLUDE_DIR
    "${WAMR_ROOT}/core/iwasm/libraries/lib-socket/inc")
set_property(TARGET socket_wasi_ext PROPERTY INTERFACE_INCLUDE_DIRECTORIES
    "$<BUILD_INTERFACE:${WAMR_SOCKET_INCLUDE_DIR}>")
list(APPEND LWIP_TARGETS socket_wasi_ext)
endif()

add_library(
	lwip STATIC
	${lwip_SRCS}
	${lwip_core_SRCS}
)

if(TARGET socket_wasi_ext)
	target_link_libraries(lwip socket_wasi_ext)
endif()

target_include_directories(
	lwip
	PRIVATE ${LWIP_DIR}/Third_Party/STM32CubeF7/Middlewares/Third_Party/LwIP/system
	PRIVATE ${LWIP_DIR}/src/core
	PRIVATE ${LWIP_DIR}/src/netif
	PRIVATE ${LWIP_DIR}/src/include
	PRIVATE ${LWIP_CORE_DIR}/src
	PRIVATE ${LWIP_CORE_DIR}/src/include
	PRIVATE ${LWIP_CORE_DIR}/system
	PRIVATE ${cmsis_DIR}/include
	PRIVATE ${WAMR_SOCKET_INCLUDE_DIR}
	PRIVATE ${PROJECT_SOURCE_DIR}/../../library/include
)

set(INSTALL_CMAKE_DIR ${PROJECT_SOURCE_DIR}/public)

install(
	DIRECTORY ${LWIP_DIR}/Third_Party/STM32CubeF7/Middlewares/Third_Party/LwIP/system/arch/
	DESTINATION ${INSTALL_CMAKE_DIR}/include/system/arch
)

install(
	DIRECTORY ${LWIP_CORE_DIR}/src/include/
	DESTINATION ${INSTALL_CMAKE_DIR}/include/lwip
)
install(
	DIRECTORY ${LWIP_DIR}/src/include/
	DESTINATION ${INSTALL_CMAKE_DIR}/include/posix
)

install(
	TARGETS ${LWIP_TARGETS}
	DESTINATION     ${INSTALL_CMAKE_DIR} 
	EXPORT lwip-export
    LIBRARY         DESTINATION lib
    INCLUDES        DESTINATION include
    PUBLIC_HEADER   DESTINATION include
)
install(
	EXPORT lwip-export 
    FILE    lwip-config.cmake
	DESTINATION ${INSTALL_CMAKE_DIR}
    EXPORT_LINK_INTERFACE_LIBRARIES
)
